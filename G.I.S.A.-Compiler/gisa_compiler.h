#ifndef COMMON_H
#define COMMON_H


#define IDENT           0   // 식별자. [a-zA-Z_][a-zA-Z0-9_]*\b
#define NUM_INT         1   // 상수 정수. [0-9]+\b

#define KW_INT          2   // 키워드 int
#define KW_VOID         3   // 키워드 void
#define KW_RETURN       4   // 키워드 return

#define OPEN_PAREN      5   // (
#define CLOSE_PAREN     6   // )
#define OPEN_BRACE      7   // {
#define CLOSE_BRACE     8   // }

#define PN_SEMI         9   // ;

#define OP_TILDE        10  // ~
#define OP_MINUS        11  // -
#define OP_NEG          12  // -
#define OP_DECREMENT    13  // --

#define OP_ADD          14  // +
#define OP_SUB          15  // -
#define OP_MUL          16  // *
#define OP_DIV          17  // /
#define OP_MOD          18  // %

#define OP_AND          19  // &
#define OP_OR           20  // |
#define OP_XOR          21  // ^
#define OP_SHL          22  // <<
#define OP_ASR          23  // >>, 추후 signed/unsigned 타입 추가시 LSR, ASR 구분할 것.

#define OP_LOGIC_NOT    24  // !
#define OP_LOGIC_AND    25  // &&
#define OP_LOGIC_OR     26  // ||
#define OP_EQ           27  // ==
#define OP_NE           28  // !=
#define OP_LT           29  // <
#define OP_GT           30  // >
#define OP_LE           31  // <=
#define OP_GE           32  // >=

#define OP_ASSIGN       33  // =

#define OP_ADDEQ        34
#define OP_SUBEQ        35
#define OP_MULEQ        36
#define OP_DIVEQ        37
#define OP_MODEQ        38
#define OP_ANDEQ        39
#define OP_OREQ         40
#define OP_XOREQ        41
#define OP_SHLEQ        42
#define OP_ASREQ        43

#define OP_INCREMENT    44
#define OP_PRE_INCRE    45
#define OP_POST_INCRE   46
#define OP_PRE_DECRE    47
#define OP_POST_DECRE   48

#define KW_IF           49 
#define KW_ELSE         50
#define OP_QUESTION     51
#define OP_COLON        52

#define KW_GOTO         53

#define KW_DO           54
#define KW_WHILE        55
#define KW_FOR          56
#define KW_BREAK        57
#define KW_CONTINUE     58

#define KW_SWITCH       59
#define KW_CASE         60
#define KW_DEFAULT      61

#define PN_COMMA        62

#define KW_STATIC       63
#define KW_EXTERN       64


#define NUM_LONG        65
#define KW_LONG         66
#define KW_SHORT        67

#define NUM_UINT        68
#define NUM_ULONG       69
#define KW_SIGNED       70
#define KW_UNSIGNED     71

#define OP_LSR          72

#define KW_POINTER      73
#define OP_DEREFER      74
#define OP_ADDROF       75
#define TYPE_FUNC       76

#define OPEN_BRACK      77   // [
#define CLOSE_BRACK     78   // ]
#define TYPE_ARRAY      79
#define OP_DECLR        80

#define KW_CHAR         81
#define NUM_CHAR        82
#define STR_CHAR        83
#define KW_NOSIGN       84
#define KW_SIZEOF       85
#define KW_NOPARAM      86
#define KW_STRUCT       87
#define OP_DOT          88
#define OP_ARROW        89
#define STRUCT_MEMBER   90


#define NT_PROGRAM      100
#define NT_FUNC_DECLR   101
#define NT_SPECIFIER_LIST   102
#define NT_SPECIFIER   103
#define NT_SPECIFIER_MULTI  104
#define NT_PARAM_LIST   105
#define NT_PARAM_MULTI  106
#define NT_TYPE_LIST    107
#define NT_TYPE_MULTI   109
#define NT_FUNC_CONTENT 110
#define NT_BLOCK        111
#define NT_INSTR_LIST   112
#define NT_INSTR        113
#define NT_CONTENT      114
#define NT_ELSE         115
#define NT_LABEL        116
#define NT_DECLR        117
#define NT_VAR_DECLR    118
#define NT_ASSIGN       119
#define NT_FOR_INIT     120
#define NT_FOR_EXP      121
#define NT_EXP          122
#define NT_FACTOR       123
#define NT_POSTFIX      124
#define NT_ARG_LIST     125
#define NT_ARG          126
#define NT_UNARY_OP     127
#define NT_BINARY_OP    128
#define NT_TYPE         129
#define NT_CAST         130
#define NT_IDENT_DECLR  131
#define NT_IDENT_BACKSIDE   132
#define NT_IDENT_MAIN   133
#define NT_CAST_DECLR   134
#define NT_PARAM        135
#define NT_ARRAY        136
#define NT_INIT         137
#define NT_INIT_LIST    138
#define NT_IS_COMMA     139
#define NT_UNARY_EXP    140
#define NT_ARRAY_EXP    141
#define NT_NUM          142
#define NT_STRING_LIST  143
#define NT_RETURN_EXP   144
#define NT_CAST_UNARY_EXP   146
#define NT_SIZEOF_EXP   147
#define NT_STRUCT_DECLR 148
#define NT_STRUCT_CONTENT   149

#define NT_FUNCTION     145


#define SEM_SYMBOL      150
#define SEM_TYPE        151

#define NT_MEMBER_DECLR 160
#define NT_MEMBER_LIST  161
#define NT_DOT          162
#define NT_ARROW        163


#define TAG_PROGRAM     300
#define TAG_FUNCTION    301
#define TAG_PARAM_LIST  302
#define TAG_INSTR       303
#define TAG_LINE        304
#define TAG_LINE_SET    305
#define TAG_TEMP        306
#define TAG_MOV         307
#define TAG_BRANCH      308
#define TAG_LABEL       309
#define TAG_LABEL_MAKE  310
#define TAG_COND        311
#define TAG_CMP         312 //
#define TAG_BLOCK       313
#define TAG_NOP         314
#define TAG_FUNC_CALL   315
#define TAG_GLOBAL      316
#define TAG_GLOBAL_LIST 317
#define TAG_STATIC_VAR  318
#define TAG_STATIC_LIST 319
#define TAG_SIGNEXT     320
#define TAG_ZEROEXT     321
#define TAG_BYTECUT     322
#define TAG_DEREFER     323
#define TAG_GET_ADDR    324
#define TAG_LOAD        325
#define TAG_STORE       326
#define TAG_LOAD_WITH_OFFSET    327
#define TAG_STORE_WITH_OFFSET   328
#define TAG_MEMBER_POS  329
#define TAG_TEMP_POINTER    330

#define NUM_IMM         349
#define TYPE_BYTEWIDTH  350
#define TYPE_VOID       351

#define COND_EQ         385
#define COND_NE         386
#define COND_CS         387
#define COND_HS         387
#define COND_CC         388
#define COND_LO         388
#define COND_MI         389
#define COND_PL         390
#define COND_VS         391
#define COND_VC         392
#define COND_HI         393
#define COND_LS         394
#define COND_GE         395
#define COND_LT         396
#define COND_GT         397
#define COND_LE         398
#define COND_AL         399


#define ASM_PROGRAM     200
#define ASM_FUNCTION    201
#define ASM_INSTR       202
#define ASM_RET         203
#define ASM_REGISTER    204
#define ASM_LINE        205
#define ASM_LINE_SET    206
#define ASM_STACK       207
#define ASM_PROLOGUE    208
#define ASM_EPILOGUE    209
#define ASM_BLOCK       210
#define ASM_STATIC_LIST 211
#define ASM_GLOBAL_LIST 212
#define ASM_DATA_AREA   213
#define ASM_STATIC_VAR  214

#define ASM_MOV         400
#define ASM_ADD         401
#define ASM_SUB         402
#define ASM_CMP         404
#define ASM_MUL         405
#define ASM_DIV         409
#define ASM_MOD         411
#define ASM_NOT         436
#define ASM_LDR         440
#define ASM_LDRSB       442
#define ASM_LDRSH       444
#define ASM_STR         445
#define ASM_STRB        446
#define ASM_STRH        447
#define ASM_B           450

#define ASM_MOVH        403
#define ASM_MULH        406
#define ASM_MULHU       407
#define ASM_MULFX       408
#define ASM_DIVU        410
#define ASM_MODU        412
#define ASM_SHL         424
#define ASM_LSR         425
#define ASM_ASR         426
#define ASM_ROL         427
#define ASM_ROR         428
#define ASM_AND         433
#define ASM_OR          434
#define ASM_XOR         435
#define ASM_BCHK        437
#define ASM_LDRB        441
#define ASM_LDRH        443
#define ASM_JMP         451
#define ASM_JMPL        452

#define ASM_LABEL       490


#define LEXING_EOF      999
/*
reg 0=ret_val
reg 1=rD
reg 2=rA
reg 3=rB
reg 13=stack_start_addr (더 큰 주소, 위쪽)
reg 14=stack_end_addr
reg 15=ret_pc
*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdint.h>


typedef struct {
    int token_number;
    int token_value;
} Lexeme;

typedef struct {
    char lexeme_name[50];
    int name_number;
} Lexeme_value;

typedef struct {
    Lexeme *lexeme_list;
    int lexeme_count;
    Lexeme_value *value_table;
    int value_count;
} Lexer_result;

typedef struct Node {
    Lexeme token;
    struct Node * son;
    struct Node * brother;
} Node;

typedef struct Symbol_location {
    int type;       // 0: 일반 변수, 1: 라벨
    int location;
} Symbol_location;

typedef struct Symbol_info {
    int name;   // IDENT의 value
    int id;     // 모든 테이블에서 겹치지 않는 고유번호. 스코프 위치 함유.
    Node * type_tree;
    int size;
    Symbol_location location;
    int is_func;    // 0: 변수, 1: 함수
    int having_body; // (함수일 경우) 0: 선언만 완료된 상태, 1: 정의까지 완료. (변수일 경우 항상 0)
    int is_linkage; // 0: linkage 없음, 1: 있음
    int is_global;  // 0: global 아님, 1: global임
    int init_option;    // 0: init 없음(일반변수 or 함수), 1: init_value로 초기값 확정, 2: 아직 모름, 3: 초기화 안함
    int init_value; // init_option이 1인 경우만 활성화.
    Node * init_val_list; // init_option이 1이고 NULL이 아닌 경우만 활성화.
} Symbol_info;

typedef struct Label_info {
    int name;   // IDENT의 value
    int id;     // 모든 테이블에서 겹치지 않는 고유번호. 스코프 위치 함유.
} Label_info;

typedef struct Switch_info {
    int is_default;   // 0: case, 1: default
    int name;   // IDENT의 value
    int id;     // 모든 테이블에서 겹치지 않는 고유번호. 스코프 위치 함유.
} Switch_info;

typedef struct Str_mem_info {
    int name;   // IDENT의 value
    Node * type_tree;
    int offset;
    struct Str_mem_info * next_mem;
} Str_mem_info;

typedef struct Struct_info {
    int name;   // IDENT의 value
    int id;     // 모든 테이블에서 겹치지 않는 고유번호. 스코프 위치 함유.
    int size;
    int alignment;
    Str_mem_info * members;
} Struct_info;


typedef struct {
    Symbol_info ** symbols;
    int count;
    int limit;
} Symbol_table;

typedef struct {
    Label_info ** labels;
    int count;
    int limit;
} Label_table;

typedef struct {
    Switch_info ** cases;
    int count;
    int limit;
} Switch_table;

typedef struct {
    Struct_info ** structs;
    int count;
    int limit;
} Struct_table;


int lexval_manager (char *name);
char * lexval_finder (int table_num);
int check_right_word_boundary(char right);
Lexer_result lexer(char *prep_name, char *lex_name);
Node * parser(Lexer_result lex_input, char *parse_name);
Node * semantic_analyzer(Node * parse_input, char * symbast_name);
Node * tag_generator(Node * parse_input, char * tagtree_name);
Node * code_generator(Node * parse_input, char * codegentree_name);
void code_emitter(Node * codegen_result, char * codegentree_name);

void lexer_result_printer(Lexer_result lexer_result);
void bin_tree_printer(Node * tree_top);
void bin_tree_file_printer(Node * tree_top, FILE *parsefp);
void tree_malloc_cleaner(Node * node);
Node * node_maker(Node *  n_son, Node *  n_brother, int n_num, int n_val);
Node * line_maker(int line_type, int p1_num, int p1_val, int p2_num, int p2_val, int p3_num, int p3_val);
Node * get_son(Node * node);
Node * get_brother(Node * node);
Node * copy_tree(Node * node);
int compare_tree(Node * node_A, Node * node_B);
int is_tree_having_token_number(Node * node, int number);


extern int temp_count;
extern Lexeme_value * lex_val_table;
extern int symbol_id_count, label_id_count;
extern Switch_table ** case_table_list;
extern Symbol_info * symbol_finder_from_symbol_node(Node * symbol_node);
extern Symbol_info * symbol_finder_from_symbol_id(int symbol_id);
extern Symbol_info * symbol_finder_from_symbol_name(int symbol_name);
extern Symbol_table * temp_table;
extern int type_tree_size(Node * node);
extern int stack_location;
extern Node * static_init_type_checker(Node * type, Node * init_tree);
extern int char_to_ascii (char * val);
extern void node_token_changer(Node * node_A, Node * node_B);
extern void node_son_changer(Node * node_A, Node * node_B);
extern void node_brother_changer(Node * node_A, Node * node_B);
extern Struct_info * struct_finder_from_struct_id(int struct_id);
Str_mem_info * member_finder_from_struct_using_member_name(Struct_info * str, int member_name);



#endif