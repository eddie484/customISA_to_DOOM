`include "defines.v"

(* noprune *) (* keep_hierarchy *) module GISA_CPU (clk, nRESET, uart_receive, reg_0, reg_1, reg_2, reg_3, reg_4, reg_5, reg_6, reg_7, reg_8, reg_9, reg_10, reg_11, reg_12, reg_13, reg_14, reg_15, dmrw_DMEM, dmen_DMEM, valE_DMEM, wdata_DMEM, dmsize_DMEM, dmsext_DMEM, is_finished_SDRAM, read_SDRAM);

	input clk, nRESET;
	input [32:0] uart_receive;
	
	output dmrw_DMEM, dmen_DMEM, dmsext_DMEM;
	output [1:0] dmsize_DMEM;
	output [31:0] reg_0, reg_1, reg_2, reg_3, reg_4, reg_5, reg_6, reg_7, reg_8, reg_9, reg_10, reg_11, reg_12, reg_13, reg_14, reg_15;
	output [31:0] valE_DMEM, wdata_DMEM;
	
	input is_finished_SDRAM;
	input [31:0] read_SDRAM;
	

	wire [31:0] pc_computed;
	
	

	// ----- Pipeline Controller -----
	
	wire stall_F, stall_D, stall_E, stall_M;
	wire bubble_D, bubble_E, bubble_M, bubble_W;
	
	wire [5:0] icode_D, icode_E;
	wire [3:0] rA_D, rB_D, rD_E;
	wire mispred_E, cal_finished_E, dmen_M;
	
	wire [31:0] valE_M;
	
	pipeline_controller pipecon_module (icode_D, icode_E, rA_D, rB_D, rD_E, mispred_E, cal_finished_E, valE_M[31:26], dmen_M, is_finished_SDRAM, stall_F, stall_D, stall_E, stall_M, bubble_D, bubble_E, bubble_M, bubble_W);
	
	
	
	// ----- Fetch Level -----
	
	wire [31:0] pc_F, pc_IMEM, predPC_F, PCplus4_F, instr_F;
	
	
	pipereg_F PR_F (clk, nRESET, stall_F, pc_computed, pc_F, pc_IMEM);
	
	fetch F (clk, nRESET, pc_F, pc_IMEM, predPC_F, PCplus4_F, instr_F, stall_F);
	
	
	
	// ----- Decode Level -----
		
	wire [31:0] valA_D, valB_D, wdata_D, PCplus4_D, pc_D, instr_D;
	wire [3:0] aluop_D, cond_D, rD_D;
	wire [1:0] mulsel_D, dmsize_D;
	wire load_D, dmen_D, dmrw_D, sign_D, lk_D, dmsext_D, setcc_D, branch_D, wben_D, jump_D, divfx_D;
	
	// reg write를 위한 와이어
	wire [31:0] valD_W;
	wire [3:0] rD_W;
	wire wben_W;
	
	// data forwarding을 위한 와이어
	wire [31:0] fwd_E, fwd_M;
	wire [3:0] rD_M;
	wire wben_E, wben_M;
	
	// onboard debugging을 위한 와이어
	wire [31:0] reg_0, reg_1, reg_2, reg_3, reg_4, reg_5, reg_6, reg_7, reg_8, reg_9, reg_10, reg_11, reg_12, reg_13, reg_14, reg_15;

	
	pipereg_D PR_D (clk, nRESET, stall_D, bubble_D, pc_F, instr_F, PCplus4_F, pc_D, instr_D, PCplus4_D);
	
	decode D (clk, nRESET, instr_D, pc_D, icode_D, load_D, dmen_D, dmrw_D, aluop_D, sign_D, mulsel_D, lk_D, valA_D, valB_D, wdata_D, dmsize_D, dmsext_D, setcc_D, cond_D, branch_D, divfx_D, rD_D, wben_D, jump_D, rA_D, rB_D, wben_W, rD_W, valD_W, fwd_E, fwd_M, rD_E, rD_M, wben_E, wben_M,  reg_0, reg_1, reg_2, reg_3, reg_4, reg_5, reg_6, reg_7, reg_8, reg_9, reg_10, reg_11, reg_12, reg_13, reg_14, reg_15);

	
	
	// ----- Execute Level -----
	
	wire [31:0] valA_E, valB_E, valE_E, wdata_E, PCplus4_E;
	wire [3:0] aluop_E, cond_E;
	wire [1:0] mulsel_E, dmsize_E;
	wire load_E, dmen_E, dmrw_E, sign_E, lk_E, dmsext_E, setcc_E, branch_E, divfx_E;
	
	
	pipereg_E PR_E (clk, nRESET, stall_E, bubble_E, icode_D, load_D, dmen_D, dmrw_D, aluop_D, sign_D, mulsel_D, lk_D, valA_D, valB_D, wdata_D, dmsize_D, dmsext_D, setcc_D, cond_D, branch_D, divfx_D, PCplus4_D, rD_D, wben_D, icode_E, load_E, dmen_E, dmrw_E, aluop_E, sign_E, mulsel_E, lk_E, valA_E, valB_E, wdata_E, dmsize_E, dmsext_E, setcc_E, cond_E, branch_E, divfx_E, PCplus4_E, rD_E, wben_E);
	
	execute E (clk, nRESET, aluop_E, sign_E, mulsel_E, lk_E, valA_E, valB_E, setcc_E, cond_E, branch_E, divfx_E, PCplus4_E, valE_E, mispred_E, fwd_E, cal_finished_E);

	
	
	// ----- Memory Level -----
	
	wire [31:0] valM_DMEM, valM_M, PCplus4_M;
	wire [5:0] icode_M;
	wire [1:0] dmsize_M;
	wire load_M, lk_M, dmsext_M;
	
	wire [31:0] valE_DMEM, wdata_DMEM;
	wire [1:0] dmsize_DMEM;
	wire dmen_DMEM, dmrw_DMEM, dmsext_DMEM;
	
	
	
	
	pipereg_M PR_M (clk, nRESET, stall_M, bubble_M, icode_E, load_E, dmen_E, dmrw_E, lk_E, valE_E, wdata_E, dmsize_E, dmsext_E, PCplus4_E, rD_E, wben_E, icode_M, load_M, lk_M, valE_M, dmsize_M, dmsext_M, PCplus4_M, rD_M, wben_M, dmen_M, valE_DMEM, wdata_DMEM, dmsize_DMEM, dmen_DMEM, dmrw_DMEM, dmsext_DMEM);

	memory M (clk, nRESET, valE_M, dmsize_M, dmsext_M, valE_DMEM, wdata_DMEM, dmsize_DMEM, dmen_DMEM, dmrw_DMEM, dmsext_DMEM, valM_DMEM);

	assign valM_M = (valE_M == `MEMM_UART || valE_M == `MEMM_UART_STATUS) ? uart_receive : (valE_M[31:26] == 6'b1111_01) ? read_SDRAM : valM_DMEM;
	assign fwd_M = lk_M ? PCplus4_M : (load_M ? valM_M : valE_M);

	
	// ----- Write Level -----	
	
	wire [31:0] valE_W, valM_W, PCplus4_W;
	wire [5:0] icode_W;
	wire load_W, lk_W;
	
	pipereg_W PR_W (clk, nRESET, bubble_W, icode_M, load_M, lk_M, valE_M, valM_M, PCplus4_M, rD_M, wben_M, icode_W, load_W, lk_W, valE_W, valM_W, PCplus4_W, rD_W, wben_W);

	write_back W (load_W, lk_W, valE_W, valM_W, PCplus4_W, valD_W);
	
	
	
	// ----- PC control -----
	
	assign pc_computed = mispred_E ? (valB_E[31] ? PCplus4_E : valE_E) : (jump_D ? valB_D : predPC_F);
	
	


endmodule