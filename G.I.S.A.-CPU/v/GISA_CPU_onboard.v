(* noprune *) module GISA_CPU_onboard (CLOCK0_50, switch, button, rdx, tdx, led, HDMI_TX_CLK, HDMI_TX_HS, HDMI_TX_VS, HDMI_TX_D, HDMI_TX_DE, HDMI_I2C_SCL, HDMI_I2C_SDA, HDMI_TX_INT);
	
	input CLOCK0_50;
	input [3:0] switch;
	input [1:0] button;
	input rdx;
	
	output [7:0] led;
	output tdx;
	
	wire [31:0] reg_0, reg_1, reg_2, reg_3, reg_4, reg_5, reg_6, reg_7, reg_8, reg_9, reg_10, reg_11, reg_12, reg_13, reg_14, reg_15;
	
	wire [32:0] uart_receive;
	wire dmrw_DMEM, dmen_DMEM;
	wire [31:0] valE_DMEM, wdata_DMEM;
	

	wire [1:0] button_not;
	assign button_not = ~button[1:0];
	
	wire clk, nRESET, locked;
	assign pll_RESET = !((switch == 4'b1111) && (button_not == 2'b11));
	assign nRESET = (!((switch == 4'b1111) && (button_not == 2'b11))) && locked;
	
	pll pll_module(.refclk(CLOCK0_50), .rst(!pll_RESET), .locked(locked), .outclk_0(clk));
	
	GISA_CPU GISA_CPU_module (clk, nRESET, uart_receive, reg_0, reg_1, reg_2, reg_3, reg_4, reg_5, reg_6, reg_7, reg_8, reg_9, reg_10, reg_11, reg_12, reg_13, reg_14, reg_15, dmrw_DMEM, dmen_DMEM, valE_DMEM, wdata_DMEM);
	
	
	
	
	
	
/* ****************************************
*******************************************
*******************************************
***********                     ***********
***********    OnBoard Logic    ***********
***********                     ***********
*******************************************
*******************************************
**************************************** */

	// ----- LED Debugging -----
	
	wire [31:0] selected_reg;
	wire [7:0] selected_bit;
	
	assign selected_reg = (switch == 4'b0000) ? reg_0 :
								 (switch == 4'b0001) ? reg_1 :
								 (switch == 4'b0010) ? reg_2 :
								 (switch == 4'b0011) ? reg_3 :
								 (switch == 4'b0100) ? reg_4 :
								 (switch == 4'b0101) ? reg_5 :
								 (switch == 4'b0110) ? reg_6 :
								 (switch == 4'b0111) ? reg_7 :
								 (switch == 4'b1000) ? reg_8 :
								 (switch == 4'b1001) ? reg_9 :
								 (switch == 4'b1010) ? reg_10 :
								 (switch == 4'b1011) ? reg_11 :
								 (switch == 4'b1100) ? reg_12 :
								 (switch == 4'b1101) ? reg_13 :
								 (switch == 4'b1110) ? reg_14 : reg_15;
								 

	assign selected_bit = (selected_reg >> (button_not * 8));
	assign led = ~selected_bit;
	
	
	
	// ----- UART -----
	
	uart_wrapper uart (clk, nRESET, dmrw_DMEM, dmen_DMEM, valE_DMEM, wdata_DMEM, rdx, tdx, uart_receive);
	
	
	
	// ----- HDMI -----
	
	inout HDMI_I2C_SCL;
	inout HDMI_I2C_SDA;
	input HDMI_TX_INT;
	
	output HDMI_TX_CLK;
	output HDMI_TX_HS;
	output HDMI_TX_VS;
	output [23:0] HDMI_TX_D;
	output HDMI_TX_DE;
		
	wire [7:0] hdmi_b;
	wire [7:0] hdmi_g;
	wire [7:0] hdmi_r;
	wire disp_clk;
	wire disp_de;
	wire disp_hs;
	wire disp_vs;
	
	sys_pll hdmi_sys_pll_module (.refclk(CLOCK0_50), .rst(!nRESET), .outclk_0(disp_clk));
	I2C_HDMI_Config u_I2C_HDMI_Config (.iCLK(CLOCK0_50), .iRST_N(nRESET), .I2C_SCLK(HDMI_I2C_SCL), .I2C_SDAT(HDMI_I2C_SDA), .HDMI_TX_INT(HDMI_TX_INT), .READY(HDMI_READY));
	vga_controller hdmi_ins(.iRST_n(nRESET), .iVGA_CLK(disp_clk), .cpu_clk(clk), .dmrw(dmrw_DMEM), .dmen(dmen_DMEM), .waddr(valE_DMEM), .wdata(wdata_DMEM), .oBLANK_n(disp_de), .oHS(disp_hs), .oVS(disp_vs), .b_data(hdmi_b), .g_data(hdmi_g), .r_data(hdmi_r));	
							 
							 
	assign HDMI_TX_CLK	= disp_clk;
	assign HDMI_TX_D		= {hdmi_r,hdmi_g,hdmi_b};
	assign HDMI_TX_DE		= disp_de;
	assign HDMI_TX_HS		= disp_hs;
	assign HDMI_TX_VS		= disp_vs;	
	
	
	
	
endmodule	