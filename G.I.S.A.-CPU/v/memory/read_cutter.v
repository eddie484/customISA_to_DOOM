(* keep_hierarchy *) module read_cutter (dmsize_in, dmsext_in, addr, rdata, result_out);

	input [1:0] dmsize_in, addr;
	input dmsext_in;
	input [31:0] rdata;
	
	(* keep *) output reg [31:0] result_out;
	

	always @(*) begin
		result_out = 32'b0;
		
		case (dmsize_in) // read
			2'b00: result_out = rdata;
			2'b01: begin
				case (addr[1:0])
					2'b00: result_out = dmsext_in ? {{24{rdata[7]}}, rdata[7:0]} : {24'b0, rdata[7:0]};
					2'b01: result_out = dmsext_in ? {{24{rdata[15]}}, rdata[15:8]} : {24'b0, rdata[15:8]};
					2'b10: result_out = dmsext_in ? {{24{rdata[23]}}, rdata[23:16]} : {24'b0, rdata[23:16]};
					2'b11: result_out = dmsext_in ? {{24{rdata[31]}}, rdata[31:24]} : {24'b0, rdata[31:24]};
					default: ;
				endcase
			end
			2'b10: begin
				case (addr[1:0])
					2'b00: result_out = dmsext_in ? {{16{rdata[15]}}, rdata[15:0]} : {16'b0, rdata[15:0]};
					2'b10: result_out = dmsext_in ? {{16{rdata[31]}}, rdata[31:16]} : {16'b0, rdata[31:16]};
					default: ;
				endcase
			end
			default: result_out = 32'b0;
		endcase	
	end
endmodule