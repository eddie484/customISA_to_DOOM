(* keep_hierarchy *) module dmem (clk, nRESET, valE_in, dmsize_in, dmsext_in, addr_DMEM, shifted_wdata_DMEM, byte_enabled_DMEM, dmen_DMEM, dmrw_DMEM, dmsext_DMEM, valM_out);

	input clk, nRESET;
	input [31:0] valE_in;
	input [1:0] dmsize_in;
	input dmsext_in;
	
	input [31:0] addr_DMEM, shifted_wdata_DMEM;
	input [3:0] byte_enabled_DMEM;
	input dmen_DMEM, dmrw_DMEM, dmsext_DMEM;
	
	(* keep *) output reg [31:0] valM_out;
	
	wire [31:0] rdata;

	
	dmem_ram_1port dmem_ram_1port_module (.data(shifted_wdata_DMEM), .address(addr_DMEM), .wren(dmrw_DMEM), .clock(clk), .clken(dmen_DMEM), .rden(!dmrw_DMEM), .byteena(byte_enabled_DMEM), .q(rdata));
	
	
	always @(*) begin
		valM_out = 32'b0;
		
		case (dmsize_in) // read
			2'b00: valM_out = rdata;
			2'b01: begin
				case (valE_in[1:0])
					2'b00: valM_out = dmsext_in ? {{24{rdata[7]}}, rdata[7:0]} : {24'b0, rdata[7:0]};
					2'b01: valM_out = dmsext_in ? {{24{rdata[15]}}, rdata[15:8]} : {24'b0, rdata[15:8]};
					2'b10: valM_out = dmsext_in ? {{24{rdata[23]}}, rdata[23:16]} : {24'b0, rdata[23:16]};
					2'b11: valM_out = dmsext_in ? {{24{rdata[31]}}, rdata[31:24]} : {24'b0, rdata[31:24]};
					default: ;
				endcase
			end
			2'b10: begin
				case (valE_in[1:0])
					2'b00: valM_out = dmsext_in ? {{16{rdata[15]}}, rdata[15:0]} : {16'b0, rdata[15:0]};
					2'b10: valM_out = dmsext_in ? {{16{rdata[31]}}, rdata[31:16]} : {16'b0, rdata[31:16]};
					default: ;
				endcase
			end
			default: valM_out = 32'b0;
		endcase	
	end
	
endmodule