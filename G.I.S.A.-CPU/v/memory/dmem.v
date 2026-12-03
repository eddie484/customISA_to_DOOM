(* keep_hierarchy *) module dmem (clk, nRESET, valE_in, dmsize_in, dmsext_in, valE_DMEM, wdata_DMEM, dmsize_DMEM, dmen_DMEM, dmrw_DMEM, dmsext_DMEM, valM_out);

	input clk, nRESET;
	input [31:0] valE_in;
	input [1:0] dmsize_in;
	input dmsext_in;
	
	input [31:0] valE_DMEM, wdata_DMEM;
	input [1:0] dmsize_DMEM;
	input dmen_DMEM, dmrw_DMEM, dmsext_DMEM;
	
	(* keep *) output [31:0] valM_out;
	
	wire [31:0] rdata;

	wire [31:0] wdata;
	wire [10:0] addr;
	wire [3:0] byte_enabled;
	

	
	byte_enabler byte_enable_module (clk, nRESET, valE_DMEM, wdata_DMEM, dmsize_DMEM, dmen_DMEM, dmrw_DMEM, byte_enabled, wdata, addr);
	
	dmem_ram_1port dmem_ram_1port_module (.data(wdata), .address(addr), .wren(dmrw_DMEM), .clock(clk), .clken(dmen_DMEM), .rden(!dmrw_DMEM), .byteena(byte_enabled), .q(rdata));
	
	read_cutter rcut_Module (dmsize_in, dmsext_in, valE_in[1:0], rdata, valM_out);

	
endmodule