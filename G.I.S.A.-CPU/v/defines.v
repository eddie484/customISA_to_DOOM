// Define OPCODE
`define MOV 6'b000000
`define ADD 6'b000001
`define SUB 6'b000010
`define MOVH 6'b000011
`define CMP 6'b000100
`define MUL 6'b000101
`define MULH 6'b000110
`define MULHU 6'b000111
`define MULFX 6'b001000
`define DIV 6'b001001
`define DIVU 6'b001010
`define MOD 6'b001011
`define MODU 6'b001100
`define DIVFX 6'b001101
`define SHL 6'b011000
`define ASR 6'b011001
`define LSR 6'b011010
`define ROL 6'b011011
`define ROR 6'b011100
`define AND 6'b100001
`define OR 6'b100010
`define XOR 6'b100011
`define NOT 6'b100100
`define BCHK 6'b100101
`define LDR 6'b101000
`define LDRB 6'b101001
`define LDRSB 6'b101010
`define LDRH 6'b101011
`define LDRSH 6'b101100
`define STR 6'b101101
`define STRB 6'b101110
`define STRH 6'b101111
`define B 6'b110010
`define JMP 6'b110011
`define KILL 6'b111111

// Define ALUOP
`define add 4'b0000
`define sub 4'b0001
`define mul 4'b0010
`define div 4'b0011
`define mod 4'b0100
`define shl 4'b0101
`define shr 4'b0110
`define rol 4'b0111
`define ror 4'b1000
`define and 4'b1001
`define or 4'b1010
`define xor 4'b1011
`define not 4'b1100

// Define CONDITION CODE
`define EQ 4'b0000
`define NE 4'b0001
`define CS 4'b0010
`define HS 4'b0010
`define CC 4'b0011
`define LO 4'b0011
`define MI 4'b0100
`define PL 4'b0101
`define VS 4'b0110
`define VC 4'b0111
`define HI 4'b1000
`define LS 4'b1001
`define GE 4'b1010
`define LT 4'b1011
`define GT 4'b1100
`define LE 4'b1101
`define AL 4'b1110


// Define Memory Map
`define MEMM_HDMI_DATA 15'h7FFE	// 32'hFFFC_0000
`define MEMM_HDMI_INDEX 22'h3F_FFFF	// 32'hFFFF_FC00
`define MEMM_UART 32'hFFFF_0000
`define MEMM_UART_STATUS 32'hFFFF_0004
`define MEMM_SDRAM_ADDR 6'b1111_01	// 32'b1111_0100_0000_0000__0000_0000_0000_0000 ~32'b1111_0111_1111_1111__1111_1111_1111_1111. 판별부: 32'hF400_0000