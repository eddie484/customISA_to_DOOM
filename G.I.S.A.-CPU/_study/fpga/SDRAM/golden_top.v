module golden_top(

      ///////// CLOCK /////////
      input CLOCK0_50,

      ///////// KEY /////////
      input [1:0] KEY, //BUTTON is Low-Active

      ///////// SW /////////
      input [3:0] SW,

      ///////// LED /////////
      output [7:0] LED,

      ///////// SDRAM /////////
      output DRAM_CLK,	// sdram에 넣는 클럭.		pll에 연결할 핀.
      output DRAM_CKE,	// sdram on/off. 0:off, 1:on.		리셋 후에는 1 고정.
      output [1:0] DRAM_CS_n,	// 명령핀 1: 칩 선택. 0:on, 1:off.		0번 칩만 사용할 것이므로 2'b10으로 고정.
		
      output [12:0] DRAM_ADDR,	// 다용도 세팅 핀
      output [1:0] DRAM_BA,	//칩 구역 사분면 선택
      inout [15:0] DRAM_DQ,	// 데이터 in/out 포트
      output DRAM_LDQM,	// in/out 포트의 [7:0] 가림막. 0:통과, 1:차단
      output DRAM_UDQM,	// in/out 포트의 [15:8] 가림막. 0:통과, 1:차단
		
      output DRAM_WE_n,		// opcode[0]
      output DRAM_CAS_n,	// opcode[1]
      output DRAM_RAS_n		// opcode[2]


);

//=======================================================
//  REG/WIRE declarations
//=======================================================

	wire nRESET, clk, clk_late, locked;
	wire [2:0] ram_op;
	wire is_finished;
	wire [31:0] read_out;

	// FSM에서 세팅할 것: ram_op, ram_resetting, 가림막 포트 두개, addr ba dq
	
	reg rw, en;
	wire [31:0] addr;
	wire [31:0] data;
	wire [3:0] byteen;
	
	reg [2:0] state;
	
	reg [31:0] result_saver;

//=======================================================
//  Structural coding
//=======================================================

	assign nRESET = KEY[0] && locked;

	sdram_pll0 pll_module(.refclk(CLOCK0_50), .rst(!KEY[0]), .locked(locked), .outclk_0(clk), .outclk_1(clk_late));

	assign DRAM_CLK = clk_late;
	assign DRAM_CKE = nRESET;
	assign DRAM_CS_n = 2'b10;
	assign DRAM_WE_n = ram_op[0];
	assign DRAM_CAS_n = ram_op[1];
	assign DRAM_RAS_n = ram_op[2];
	
	
	sdram_fsm sdram_module(clk, nRESET, rw, en, addr, data, byteen, ram_op, DRAM_ADDR, DRAM_BA, DRAM_DQ, DRAM_LDQM, DRAM_UDQM, is_finished, read_out);

	
	// 테스트용 FSM
	always @(posedge clk or negedge nRESET) begin
		if (!nRESET) begin
			state <= 3'b000;
			rw <= 1'b0;
			en <= 1'b0;
			result_saver <= 32'b0;
		end else begin
			case (state)
				3'b000: begin	// 저장
					rw <= 1'b1;
					en <= 1'b1;
					if (is_finished == 1'b1) begin
						state <= 3'b001;
						rw <= 1'b0;
					end
				end
				
				3'b001: begin	// 읽기
					rw <= 1'b0;
					en <= 1'b1;
					if (is_finished == 1'b1) begin
						state <= 3'b010;
						en <= 1'b0;
						result_saver <= read_out;
					end
				end
				
				3'b010: begin
					if (!KEY[1] && SW[3:2] == 2'b00) state <= 3'b001;		// 버튼1을 누르면 0x0000_0000 주소에 저장된 값을 읽어온다.
					else if (!KEY[1] && SW[3:2] == 2'b01) state <= 3'b000;	// 버튼1을 누르면 0x0100_0804 주소에 AABB_CCDD를 저장한 후 읽어온다.
					else if (!KEY[1] && SW[3:2] == 2'b10) state <= 3'b000;	// 버튼1을 누르면 0x0000_0000 주소에 FFFF_FFFF를 0100으로 마스킹 저장한 후 읽어온다.
					else if (!KEY[1] && SW[3:2] == 2'b11) state <= 3'b001;	// 버튼1을 누르면 0x0100_0804 주소에 저장된 값을 읽어온다.
				end
				
				
			endcase
		end
	end
	
	assign LED = ~((SW[1:0] == 2'b11) ? result_saver[31:24] : (SW[1:0] == 2'b10) ? result_saver[23:16] : (SW[1:0] == 2'b01) ? result_saver[15:8] : result_saver[7:0]);
	assign addr = (SW[2] == 1'b1) ? 32'h0100_0804 : 32'b0;
	assign data = (SW[2] == 1'b1) ? 32'hAABB_CCDD : (SW[3] == 1'b1) ? 32'hFFFF_FFFF : 32'h1234_5678;
	assign byteen = (SW[3] == 1'b1) ? 4'b0100 : 4'b1111;


endmodule
