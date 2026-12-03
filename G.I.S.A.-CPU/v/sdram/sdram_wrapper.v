module sdram_wrapper (clk, nRESET, rw_in, en_in, addr_in, data_in, size_in, signed_in, ram_op, DRAM_ADDR, DRAM_BA, DRAM_DQ, DRAM_LDQM, DRAM_UDQM, is_finished, result_out);

	input clk, nRESET, rw_in, en_in, signed_in;
	input [31:0] addr_in; 
	input [31:0] data_in;
	input [1:0] size_in;
	
	output [2:0] ram_op;
	output [12:0] DRAM_ADDR;
	output [1:0] DRAM_BA;
	inout [15:0] DRAM_DQ;
	output DRAM_LDQM;
	output DRAM_UDQM;
	output is_finished;
	output [31:0] result_out;
	
	
	reg rw_reg, en_reg, signed_reg;
	reg [31:0] addr_reg; 
	reg [31:0] data_reg;
	reg [1:0] size_reg;
	
	wire [3:0] byte_enabled;
	wire [31:0] shifted_wdata, read_data;
	
	
	
	always @(posedge clk or negedge nRESET) begin
		if (!nRESET) begin
			rw_reg <= 1'b0;
			en_reg <= 1'b0;
			signed_reg <= 1'b0;
			addr_reg <= 32'b0;
			data_reg <= 32'b0;
			size_reg <= 2'b0;
		end else begin
			if (en_reg != 1'b1 || is_finished == 1'b1) begin
				rw_reg <= rw_in;
				en_reg <= en_in;
				signed_reg <= signed_in;
				addr_reg <= addr_in;
				data_reg <= data_in;
				size_reg <= size_in;
			end
		end
	end
	
	
	
	byte_enabler ben_module (clk, nRESET, addr_reg, data_reg, size_reg, en_reg, rw_reg, byte_enabled, shifted_wdata, );
	
	sdram_fsm sdram_controller(clk, nRESET, rw_reg, en_reg, addr_reg, shifted_wdata, byte_enabled, ram_op, DRAM_ADDR, DRAM_BA, DRAM_DQ, DRAM_LDQM, DRAM_UDQM, is_finished, read_data);

	read_cutter rcut_module (size_reg, signed_reg, addr_reg[1:0], read_data, result_out);
	
endmodule