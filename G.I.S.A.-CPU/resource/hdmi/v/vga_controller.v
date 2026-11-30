`include "v/defines.v"

module vga_controller(iRST_n, iVGA_CLK, cpu_clk, dmrw, dmen, waddr, wdata, oBLANK_n, oHS, oVS, b_data, g_data, r_data);

input iRST_n;
input iVGA_CLK, cpu_clk;
input dmrw, dmen;
input [31:0] waddr, wdata;


output  oBLANK_n;
output  oHS;
output  oVS;
output [7:0] b_data;
output [7:0] g_data;  
output [7:0] r_data;                        
///////// ////                     
reg [20:0] ADDR;
reg [23:0] bgr_data;
wire VGA_CLK_n;
wire [7:0] index;
wire [23:0] rgb_data_raw;
wire cBLANK_n,cHS,cVS,rst,cBLANK_n_delayed,cVS_delayed,cHS_delayed;
reg [9:0] x_pos;
reg [8:0] y_pos;

wire [16:0] write_data_addr;
wire [7:0] write_data_data;
wire write_data_en;
wire [7:0] write_index_addr;
wire [23:0] write_index_data;
wire write_index_en;

reg dmrw_reg, dmen_reg;
reg [31:0] waddr_reg, wdata_reg;
////
assign rst = ~iRST_n;
video_sync_generator LTM_ins (.vga_clk(iVGA_CLK),
                              .reset(rst),
                              .blank_n(cBLANK_n),
                              .HS(cHS),
                              .VS(cVS));

reg iRST_n_sync;									
always@(posedge iVGA_CLK)							
begin
	iRST_n_sync <= iRST_n;
end		
										
										////
////Addresss generator
always@(posedge iVGA_CLK,negedge iRST_n_sync)
begin
  if (!iRST_n_sync)
     ADDR<=21'd0;
  else if (cHS==1'b0 && cVS==1'b0)
     ADDR<=21'd0;
  else if (cBLANK_n==1'b1)
     ADDR<=(y_pos >> 1'b1) * 9'd320 + (x_pos >> 1'b1);
end

always@(posedge iVGA_CLK,negedge iRST_n_sync) begin
  if (!iRST_n_sync)
     x_pos<=10'd0;
  else if (x_pos > 10'd639 || !cBLANK_n)
     x_pos<=10'd0;
  else
     x_pos<= x_pos + 1'b1;
end

always@(posedge iVGA_CLK,negedge iRST_n_sync) begin
  if (!iRST_n_sync)
     y_pos<=9'd0;
  else if (y_pos > 9'd479 || !cVS)
     y_pos<=9'd0;
  else if (x_pos == 10'd639)
     y_pos<= y_pos + 1'b1;
end

//////////////////////////
//////INDEX addr.

wire [7:0] m20k_index;
img_data_2port img_data_inst (
	.data (write_data_data),
	.wraddress (write_data_addr),
	.rdaddress ( ADDR ),
	.wren(write_data_en),
	.wrclock (cpu_clk),
	.rdclock ( iVGA_CLK ),
	.q ( m20k_index )
	);
	
	
//////Color table output

img_index_2port img_index_inst (
	.data (write_index_data),
	.wraddress (write_index_addr),
	.rdaddress ( m20k_index ),
	.wren(write_index_en),
	.wrclock (cpu_clk),
	.rdclock ( iVGA_CLK ),
	.q ( rgb_data_raw )
	);
	
///////////////////
localparam PIPEDEPTH = 10;
parameter DATA_W = 27;
hyper_pipe #(.WIDTH(DATA_W), .NUM_PIPES(PIPEDEPTH)) video_control_pipe
			(.din({rgb_data_raw,cBLANK_n_delayed,cVS_delayed,cHS_delayed}), .dout ({r_data,g_data,b_data,oBLANK_n,oVS,oHS}), .clk (iVGA_CLK));
			

localparam DELAYDEPTH = 3;
parameter DATA_C = 3;
hyper_pipe #(.WIDTH(DATA_C), .NUM_PIPES(DELAYDEPTH)) hsvsblank_delay_pipe
			(.din({cBLANK_n,cVS,cHS}), .dout ({cBLANK_n_delayed,cVS_delayed,cHS_delayed}), .clk (iVGA_CLK));
			
			
/*			
reg [16:0] write_addr;
reg [7:0] write_data;		
		
always@(posedge iVGA_CLK)							
begin
	if (key == 2'b10) begin
		write_data = 8'hf0;
		if (write_addr <= 17'd38399) write_addr <= write_addr + 1'b1;
		else write_addr <= 17'b0;
	end
	else if (key == 2'b01) begin
		write_data = 8'h0f;
		if (write_addr <= 17'd76799 && write_addr > 17'd38399) write_addr <= write_addr + 1'b1;
		else write_addr <= 17'd38400;
	end
	else begin
		write_data = 8'hff;
		if (write_addr <= 17'd76799) write_addr <= write_addr + 1'b1;
		else write_addr <= 17'b0;
	end
end		
*/
always@(posedge cpu_clk)							
begin
	waddr_reg <= waddr;
	wdata_reg <= wdata;
	dmrw_reg <= dmrw;
	dmen_reg <= dmen;
end

assign write_data_addr = waddr_reg[16:0];
assign write_data_data = wdata_reg[7:0];
assign write_data_en = (dmrw_reg == 1'b1) && (dmen_reg == 1'b1) && (waddr_reg[31:17] == `MEMM_HDMI_DATA);
		
assign write_index_addr = waddr_reg[9:2];
assign write_index_data = wdata_reg[23:0];
assign write_index_en = (dmrw_reg == 1'b1) && (dmen_reg == 1'b1) && (waddr_reg[31:10] == `MEMM_HDMI_INDEX);
			

endmodule
 	
















