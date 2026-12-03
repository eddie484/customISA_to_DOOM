(* keep_hierarchy *) module byte_enabler (clk, nRESET, valE_DMEM, wdata_DMEM, dmsize_DMEM, dmen_DMEM, dmrw_DMEM, byte_enabled, wdata, addr);

	input clk, nRESET;
	input dmrw_DMEM, dmen_DMEM;
	input [1:0] dmsize_DMEM;
	input [31:0] valE_DMEM, wdata_DMEM;
	
	output reg [3:0] byte_enabled;
	output reg [31:0] wdata;
	output reg [10:0] addr;
	
	reg [1:0] write_location;
	
	
	always @(*) begin
		byte_enabled = 4'b1111;
		wdata = wdata_DMEM;
		write_location = 2'b0;
		addr = 11'b0;
		
		if (dmen_DMEM) begin
			addr = valE_DMEM[12:2];
			write_location = valE_DMEM[1:0];
			if (dmrw_DMEM) begin	// write
				case (dmsize_DMEM)
					2'b00: begin
						byte_enabled = 4'b1111;
						wdata = wdata_DMEM;
					end
					
					2'b01: begin
						case (write_location)
							2'b00: begin
									byte_enabled = 4'b0001;
									wdata = wdata_DMEM;
								end
							2'b01: begin
									byte_enabled = 4'b0010;
									wdata = wdata_DMEM << 4'b1000;
								end
							2'b10: begin
									byte_enabled = 4'b0100;
									wdata = wdata_DMEM << 5'b10000;
								end
							2'b11: begin
									byte_enabled = 4'b1000;
									wdata = wdata_DMEM << 5'b11000;
								end
							default: ;
						endcase
					end
					
					2'b10: begin
						case (write_location)
							2'b00: begin
								byte_enabled = 4'b0011;
								wdata = wdata_DMEM;
							end
							2'b10: begin
								byte_enabled = 4'b1100;
								wdata = wdata_DMEM << 5'b10000;
							end
							default: ;
						endcase
					end
					
					default: ;
				endcase		
			end 		
		end
	end
endmodule