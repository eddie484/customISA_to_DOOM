module sdram_fsm (
	input clk, 
	input nRESET,
	input rw_in, 
	input en_in, 
	input [31:0] addr_in, 
	input [31:0] data_in, 
	input [3:0] byteen_in, 
	output reg [2:0] ram_opcode, 
	output reg [12:0] option_put,
	output reg [1:0] bank,
	inout [15:0] data_port,
	output reg low_mask,
	output reg high_mask,
	output reg is_finished,
	output reg [31:0] read_out
);


	reg [3:0] state;
	reg [14:0] counter;
	reg [9:0] ref_counter;
	reg [15:0] data;
	reg is_writing;

	
	localparam START = 4'b0000;
	localparam I_PRECHARGE = 4'b0001;
	localparam I_REFRESH = 4'b0010;
	localparam I_MODESET = 4'b0011;
	
	localparam IDLE = 4'b0100;
	localparam F_REFRESH = 4'b0101;
	
	localparam R_ACTIVATE = 4'b0110;
	localparam R_READ = 4'b0111;
	localparam R_RECEIVED = 4'b1000;
	
	localparam W_ACTIVATE = 4'b1001;
	localparam W_WRITE = 4'b1010;

	
	localparam NOP = 3'b111;
	localparam ACTIVATE = 3'b011;
	localparam READ = 3'b101;
	localparam WRITE = 3'b100;
	localparam PRECHARGE = 3'b010;
	localparam REFRESH = 3'b001;
	localparam LOAD = 3'b000;
	
	assign data_port = is_writing ? data : 16'hzzzz;

	
	always @(posedge clk or negedge nRESET) begin
		if (!nRESET) begin
			state <= START;
			counter <= 15'b0;
			ref_counter <= 10'b0;
			ram_opcode <= NOP;
			option_put <= 13'b0;
			bank <= 2'b0;
			low_mask <= 1'b1;
			high_mask <= 1'b1;
			is_finished <= 1'b0;
			is_writing <= 1'b0;
			read_out <= 32'b0;
		end else begin
			if (ref_counter < 750) 
				ref_counter <= ref_counter + 1;

			case (state)
				START: begin
					counter <= counter + 1;
					if (counter >= 15'd20000) begin
						state <= I_PRECHARGE;
						counter <= 15'b0;
						ram_opcode <= PRECHARGE;
						option_put[10] <= 1'b1;
					end
				end

				I_PRECHARGE: begin
					counter <= counter + 1;
					ram_opcode <= NOP;
					option_put[10] <= 1'b0;
					if (counter >= 15'd3) begin
						state <= I_REFRESH;
						counter <= 15'd0;
						ram_opcode <= REFRESH;
					end
				end

				I_REFRESH: begin
					if (counter[5:3] == 3'b111 && counter[2:0] == 3'b111) begin
						state <= I_MODESET;
						counter <= 15'd0;
						ram_opcode <= LOAD;
						option_put[2:0] <= 3'b001;
						option_put[3] <= 1'b0;
						option_put[6:4] <= 3'b011;
						option_put[9] <= 1'b0;

					end else begin
						counter <= counter + 1;
						ram_opcode <= NOP;
						option_put[10] <= 1'b0;
						if (counter[2:0] == 3'b111) begin
							state <= I_REFRESH;
							counter[2:0] <= 3'b000;
							counter[5:3] <= counter[5:3] + 1;
							ram_opcode <= REFRESH;
						end
					end
				end

				I_MODESET: begin
					counter <= counter + 1;
					ram_opcode <= NOP;
					option_put <= 13'b0;
					low_mask <= 1'b0;
					high_mask <= 1'b0;
					if (counter >= 15'd3) begin
						state <= IDLE;
						counter <= 15'd0;
						ref_counter <= 10'b0;
						ram_opcode <= NOP;
					end
				end


				
				IDLE: begin
					is_finished <= 1'b0;

					if (ref_counter >= 10'd750) begin
						state <= F_REFRESH;
						ram_opcode <= REFRESH;
						ref_counter <= 10'b0;
					end else if (en_in == 1'b1 && rw_in == 1'b1 && is_finished != 1'b1) begin
						state <= W_ACTIVATE;
						ram_opcode <= ACTIVATE;
						bank <= addr_in[25:24];
						option_put <= addr_in[23:11];
					end else if (en_in == 1'b1 && rw_in == 1'b0 && is_finished != 1'b1) begin
						state <= R_ACTIVATE;
						ram_opcode <= ACTIVATE;
						bank <= addr_in[25:24];
						option_put <= addr_in[23:11];
					end
				end


				
				F_REFRESH: begin
					counter <= counter + 1;
					ram_opcode <= NOP;
					if (counter >= 15'd8) begin
						state <= IDLE;
						counter <= 15'b0;
						ref_counter <= 10'b0;
						ram_opcode <= NOP;
					end
				end


				
				W_ACTIVATE: begin
					counter <= counter + 1;
					ram_opcode <= NOP;
					option_put <= 13'b0;
					if (counter >= 15'd3) begin
						state <= W_WRITE;
						counter <= 15'b0;
						ram_opcode <= WRITE;
						bank <= addr_in[25:24];
						option_put <= {3'b001, addr_in[10:2], 1'b0};
						data <= data_in[15:0];
						is_writing <= 1'b1;
						low_mask <=	!byteen_in[0];
						high_mask <= !byteen_in[1];
					end
				end
				
				W_WRITE: begin
					counter <= counter + 1;
					ram_opcode <= NOP;
					data <= 16'b0;
					is_writing <= 1'b0;
					low_mask <= 1'b0;
					high_mask <= 1'b0;

					if (counter == 15'd0) begin
						data <= data_in[31:16];
						is_writing <= 1'b1;
						low_mask <= !byteen_in[2];
						high_mask <= !byteen_in[3];
					end else if (counter >= 15'd4) begin
						state <= IDLE;
						counter <= 15'b0;
						ram_opcode <= NOP;
						bank <= 2'b0;
						option_put <= 13'b0;
						is_finished <= 1'b1;
					end
				end


				
				R_ACTIVATE: begin
					counter <= counter + 1;
					ram_opcode <= NOP;
					option_put <= 13'b0;
					if (counter >= 15'd3) begin
						state <= R_READ;
						counter <= 15'b0;
						ram_opcode <= READ;
						bank <= addr_in[25:24];
						option_put <= {3'b001, addr_in[10:2], 1'b0};
						data <= 16'b0;
						is_writing <= 1'b0;
						low_mask <=	1'b0;
						high_mask <= 1'b0;
					end
				end

				R_READ: begin
					counter <= counter + 1;
					ram_opcode <= NOP;
					bank <= 2'b0;
					option_put <= 13'b0;
					if (counter >= 15'd3) begin
						if (counter == 15'd3)
							read_out[15:0] <= data_port;
						else if (counter == 15'd4) begin
							read_out[31:16] <= data_port;
						end else begin
							state <= IDLE;
							counter <= 15'b0;
							ram_opcode <= NOP;
							bank <= 2'b0;
							option_put <= 13'b0;
							is_finished <= 1'b1;
						end
					end
				end

			endcase
		end
	end
endmodule