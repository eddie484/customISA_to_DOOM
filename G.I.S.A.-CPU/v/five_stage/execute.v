`include "v/defines.v"

/*
	5단계 파이프라인 중 3단계인 Execute.
	Decode에서 얻은 제어 신호들과 피연산값들을 이용해, ALU에서 연산을 진행한다.
	NZCV reg를 이용해 연산 결과의 상태를 기록한다.
*/

(* keep_hierarchy *) module execute (clk, nRESET, aluop_in, sign_in, mulsel_in, lk_in, valA_in, valB_in, setcc_in, cond_in, branch_in, is_divfx_in, PCplus4_in, valE_out, mispred_out, fwd_out, cal_finished_out);

	input clk, nRESET;
	input [31:0] valA_in, valB_in, PCplus4_in;
	input [3:0] aluop_in, cond_in;
	input [1:0] mulsel_in;
	input sign_in, lk_in, setcc_in, branch_in, is_divfx_in;
	
	output [31:0] valE_out;
	(* keep *) output [31:0] fwd_out;
	(* keep *) output reg mispred_out;
	output cal_finished_out;
	
	wire [3:0] alucc, nzcv;
	reg taken;
	
	
	ALU ALU_module (clk, nRESET, valA_in, valB_in, sign_in, aluop_in, mulsel_in, is_divfx_in, valE_out, alucc, cal_finished_out);
	nzcv_reg nzcv_module (clk, nRESET, alucc, setcc_in, nzcv);
	
	assign fwd_out = lk_in ? PCplus4_in : valE_out;
	//assign mispred_out = (!taken && branch_in);
	
	
	
	always @(*) begin
		if (branch_in) begin
			case (cond_in)
				`EQ: taken = (nzcv[2] == 1'b1);
				`NE: taken = (nzcv[2] == 1'b0);
				`CS, `HS: taken = (nzcv[1] == 1'b1);
				`CC, `LO: taken = (nzcv[1] == 1'b0);
				`MI: taken = (nzcv[3] == 1'b1);
				`PL: taken = (nzcv[3] == 1'b0);
				`VS: taken = (nzcv[0] == 1'b1);
				`VC: taken = (nzcv[0] == 1'b0);
				`HI: taken = ((nzcv[1] == 1'b1) && (nzcv[2] == 1'b0));
				`LS: taken = ((nzcv[1] == 1'b0) || (nzcv[2] == 1'b1));
				`GE: taken = (nzcv[3] == nzcv[0]);
				`LT: taken = (nzcv[3] != nzcv[0]);
				`GT: taken = ((nzcv[2] == 1'b0) && (nzcv[3] == nzcv[0]));
				`LE: taken = ((nzcv[2] == 1'b1) || (nzcv[3] != nzcv[0]));
				`AL: taken = 1'b1;
				default: taken = 1'b0;
			endcase		
			mispred_out = branch_in && (taken ^ (valB_in[31]));
		end else begin
			taken = 1'b0;
			mispred_out = 1'b0;
		end
	end

endmodule