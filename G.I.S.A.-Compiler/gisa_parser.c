/*
    <program> ::= <declr> <program> | ε
    <func_declr> ::= <specifier_list> <ident_declr> <func_content>
    <specifier_list> ::= <specifier> <specifier_multi>
    <specifier> ::= <type> | "static" | "extern"
    <specifier_multi> ::= <specifier_list> | ε
    <type> ::= "int" | "long" | "short" | "char" | "signed" | "unsigned" | "void" | "struct" IDENT
    <ident_declr> ::= "*" <ident_declr> | <ident_backside>
    <ident_backside> ::= <ident_main> <array> | <ident_main> "(" <param_list> ")"
    <ident_main> ::= IDENT | "(" <ident_declr> ")"
    <array> ::= "[" <num> "]" <array> | ε
    <param_list> ::= "void" | <type_list> <ident_declr> <param_multi>
    <param_multi> ::= "," <type_list> <ident_declr> <param_multi> | ε
    <type_list> ::= <type> <type_multi>
    <type_multi> ::= <type_list> | ε
    <func_content> ::= <block> | ";"
    <block> ::= "{" <instr_list> "}"
    <instr_list> ::= <instr> <instr_list> | ε
    <instr> ::= <content> | <declr>
    <content> ::= "return" <return_exp> ";" | <exp> ";" | ";" | "if" "(" <exp> ")" <content> <else> | "goto" IDENT ";" | <label> | <block> | "break" ";" | "continue" ";" | "while" "(" <exp> ")" <content> | "do" <content> "while" "(" <exp> ")" ";" | "for" "(" <for_init> <for_exp> ";" <for_exp> ")" <content> | "switch" "(" <exp> ")" <content> | "case" <exp> ":" <content> | "default" ":" <content>
    <return_exp> ::= <exp> | ε
    <else> ::= "else" <content> | ε
    <label> ::= IDENT ":" <content>
    <declr> ::= <func_declr> | <var_declr> | <struct_declr>
    <var_declr> ::= <specifier_list> <ident_declr> <assign> ";"
    <assign> ::= "=" <init> | ε
    <init> ::= <exp> | "{" <init> <init_list> <is_comma> "}"
    <init_list> ::= "," <init> <init_list> | ε
    <is_comma> ::= "," | ε
    <struct_declr> ::= "struct" IDENT <struct_content> ";"
    <struct_content> ::= "{" <member_declr> <member_list> "}" | ε
    <member_declr> ::= <type_list> <ident_declr> ";"
    <member_list> ::= <member_declr> <member_list> | ε
    <for_init> ::= <var_declr> | <exp> ";" | ";"
    <for_exp> ::= <exp> | ε
    <exp> ::= <cast_unary_exp> | <exp> <binary_op> <exp> | <exp> "?" <exp> ":" <exp>
    <cast_unary_exp> ::= <unary_exp> | "(" <type_list> <cast_declr> ")" <cast_unary_exp>
    <unary_exp> ::= <unary_op> <cast_unary_exp> | "*" <cast_unary_exp> | "&" <cast_unary_exp> | <factor> | "sizeof" <sizeof_exp>
    <array_exp> ::= "[" <exp> "]" <postfix> | ε
    <sizeof_exp> ::= <unary_exp> | "(" <type_list> <cast_declr> ")"
    <factor> ::= <num> <array_exp> | IDENT <postfix> | "(" <exp> ")" <postfix> | STR_CHAR <string_list> <array_exp>
    <string_list> ::= STR_CHAR <string_list> | ε
    <cast_declr> ::= "*" <cast_declr> | "(" <cast_declr> ")" <array> | <array>
    <postfix> ::= "++" <postfix> | "--" <postfix> | "(" <arg_list> ")" <postfix> | <array_exp> | <dot> | <arrow> | ε
    <arg_list> ::= <exp> <arg> | ε
    <arg> ::= "," <exp> <arg> | ε
    <dot> ::= "." IDENT <postfix>
    <arrow> ::= "->" IDENT <postfix>
    <num> ::= NUM_INT | NUM_LONG | NUM_UINT | NUM_ULONG | NUM_CHAR
    <unary_op> ::= "~" | "-" | "!" | "++" | "--"
    <binary_op> ::= "+" | "-" | "*" | "/" | "%" | "&" | "|" | "^" | "<<" | ">>"
                    "&&" | "||" | "==" | "!=" | "<" | ">" | "<=" | ">=" | "="
                    "+=" | "-=" | "*=" | "/=" | "%=" | "&=" | "|=" | "^=" | ">>=" | "<<="

    <program> ::= <declr> <program> | ε
    <func_declr> ::= <specifier_list> <ident_declr> <func_content>
    <specifier_list> ::= <specifier> <specifier_multi>
    <specifier> ::= <type> | "KW_STATIC" | "KW_EXTERN"
    <specifier_multi> ::= <specifier_list> | ε
    <type> ::= "KW_INT" | "KW_LONG" | "KW_SHORT" | "KW_CHAR" | "KW_SIGNED" | "KW_UNSIGNED" | "KW_VOID" | "KW_STRUCT" IDENT
    <ident_declr> ::= "OP_MUL" <ident_declr> | <ident_backside>
    <ident_backside> ::= <ident_main> <array> | <ident_main> "OPEN_PAREN" <param_list> "CLOSE_PAREN"
    <ident_main> ::= IDENT | "OPEN_PAREN" <ident_declr> "CLOSE_PAREN"
    <array> ::= "OPEN_BRACK" <num> "CLOSE_BRACK" <array> | ε
    <param_list> ::= "KW_VOID" | <type_list> <ident_declr> <param_multi>
    <param_multi> ::= "PN_COMMA" <type_list> <ident_declr> <param_multi> | ε
    <type_list> ::= <type> <type_multi>
    <type_multi> ::= <type_list> | ε
    <func_content> ::= <block> | "PN_SEMI"
    <block> ::= "OPEN_BRACE" <instr_list> "CLOSE_BRACE"
    <instr_list> ::= <instr> <instr_list> | ε
    <instr> ::= <content> | <declr>
    <content> ::= "KW_RETURN" <return_exp> "PN_SEMI" | <exp> "PN_SEMI" | "PN_SEMI" | "KW_IF" "OPEN_PAREN" <exp> "CLOSE_PAREN" <content> <else> | "KW_GOTO" IDENT "PN_SEMI" | <label> | <block> | "KW_BREAK" "PN_SEMI" | "KW_CONTINUE" "PN_SEMI" | "KW_WHILE" "OPEN_PAREN" <exp> "CLOSE_PAREN" <content> | "KW_DO" <content> "KW_WHILE" "OPEN_PAREN" <exp> "CLOSE_PAREN" "PN_SEMI" | "KW_FOR" "OPEN_PAREN" <for_init> <for_exp> "PN_SEMI" <for_exp> "CLOSE_PAREN" <content> | "KW_SWITCH" "OPEN_PAREN" <exp> "CLOSE_PAREN" <content> | "KW_CASE" <exp> "OP_COLON" <content> | "KW_DEFAULT" "OP_COLON" <content>
    <return_exp> ::= <exp> | ε
    <else> ::= "KW_ELSE" <content> | ε
    <label> ::= IDENT "OP_COLON" <content>
    <declr> ::= <func_declr> | <var_declr> | <struct_declr>
    <var_declr> ::= <specifier_list> <ident_declr> <assign> "PN_SEMI"
    <assign> ::= "OP_ASSIGN" <init> | ε
    <init> ::= <exp> | "OPEN_BRACE" <init> <init_list> <is_comma> "CLOSE_BRACE"
    <init_list> ::= "PN_COMMA" <init> <init_list> | ε
    <is_comma> ::= "PN_COMMA" | ε
    <struct_declr> ::= "KW_STRUCT" IDENT <struct_content> "PN_SEMI"
    <struct_content> ::= "OPEN_BRACE" <member_declr> <member_list> "CLOSE_BRACE" | ε
    <member_declr> ::= <type_list> <ident_declr> "PN_SEMI"
    <member_list> ::= <member_declr> <member_list> | ε
    <for_init> ::= <var_declr> | <exp> "PN_SEMI" | "PN_SEMI"
    <for_exp> ::= <exp> | ε
    <exp> ::= <cast_unary_exp> | <exp> <binary_op> <exp> | <exp> "OP_QUESTION" <exp> "OP_COLON" <exp>
    <cast_unary_exp> ::= <unary_exp> | "OPEN_PAREN" <type_list> <cast_declr> "CLOSE_PAREN" <cast_unary_exp>
    <unary_exp> ::= <unary_op> <cast_unary_exp> | "OP_MUL" <cast_unary_exp> | "OP_AND" <cast_unary_exp> | <factor> | "KW_SIZEOF" <sizeof_exp>
    <array_exp> ::= "OPEN_BRACK" <exp> "CLOSE_BRACK" <postfix> | ε
    <sizeof_exp> ::= <unary_exp> | "OPEN_PAREN" <type_list> <cast_declr> "CLOSE_PAREN"
    <factor> ::= <num> <array_exp> | IDENT <postfix> | "OPEN_PAREN" <exp> "CLOSE_PAREN" <postfix> | STR_CHAR <string_list> <array_exp>
    <string_list> ::= STR_CHAR <string_list> | ε
    <cast_declr> ::= "OP_MUL" <cast_declr> | "OPEN_PAREN" <cast_declr> "CLOSE_PAREN" <array> | <array>
    <postfix> ::= "OP_INCREMENT" <postfix> | "OP_DECREMENT" <postfix> | "OPEN_PAREN" <arg_list> "CLOSE_PAREN" <postfix> | <array_exp> | <dot> | <arrow> | ε
    <arg_list> ::= <exp> <arg> | ε
    <arg> ::= "PN_COMMA" <exp> <arg> | ε
    <dot> ::= "OP_DOT" IDENT <postfix>
    <arrow> ::= "OP_ARROW" IDENT <postfix>
    <unary_op> ::= "OP_TILDE" | "OP_MINUS" | "OP_LOGIC_NOT" | "OP_INCREMENT" | "OP_DECREMENT"
    <num> ::= NUM_INT | NUM_LONG | NUM_UINT | NUM_ULONG | NUM_CHAR
    <binary_op> ::= "OP_MINUS" | "OP_ADD" | "OP_MUL" | "OP_DIV" | "OP_MOD" | "OP_AND" | "OP_OR" | "OP_XOR" | "OP_SHL" | "OP_ASR"
                    "OP_LOGIC_AND" | "OP_LOGIC_OR" | "OP_EQ" | "OP_NE" | "OP_LT" | "OP_GT" | "OP_LE" | "OP_GE" | "OP_ASSIGN"
                    "OP_ADDEQ" | "OP_SUBEQ" | "OP_MULEQ" | "OP_DIVEQ" | "OP_MODEQ" | "OP_ANDEQ" | "OP_OREQ" | "OP_XOREQ" | "OP_SHLEQ" | "OP_ASREQ"

    <program> ::= <declr> <program> | ε
    <func_declr> ::= <specifier_list> <ident_declr> <func_content>
    <specifier_list> ::= <specifier> <specifier_multi>
    <specifier> ::= <type> | 63 | 64
    <specifier_multi> ::= <specifier_list> | ε
    <type> ::= 2 | 66 | 67 | 81 | 70 | 71 | 3 | 87 0
    <ident_declr> ::= 16 <ident_declr> | <ident_backside>
    <ident_backside> ::= <ident_main> <array> | <ident_main> 5 <param_list> 6
    <ident_main> ::= 0 | 5 <ident_declr> 6
    <array> ::= 77 <num> 78 <array> | ε
    <param_list> ::= 3 | <type_list> <ident_declr> <param_multi>
    <param_multi> ::= 62 <type_list> <ident_declr> <param_multi> | ε
    <type_list> ::= <type> <type_multi>
    <type_multi> ::= <type_list> | ε
    <func_content> ::= <block> | 9
    <block> ::= 7 <instr_list> 8
    <instr_list> ::= <instr> <instr_list> | ε
    <instr> ::= <content> | <declr>
    <content> ::= 4 <return_exp> 9 | <exp> 9 | 9 | 49 5 <exp> 6 <content> <else> | 53 0 9 | <label> | <block> | 57 9 | 58 9 | 55 5 <exp> 6 <content> | 54 <content> 55 5 <exp> 6 9 | 56 5 <for_init> <for_exp> 9 <for_exp> 6 <content> | 59 5 <exp> 6 <content> | 60 <exp> 52 <content> | 61 52 <content>
    <return_exp> ::= <exp> | ε
    <else> ::= 50 <content> | ε
    <label> ::= 0 52 <content>
    <declr> ::= <func_declr> | <var_declr> | <struct_declr>
    <var_declr> ::= <specifier_list> <ident_declr> <assign> 9
    <assign> ::= 33 <init> | ε
    <init> ::= <exp> | 7 <init> <init_list> <is_comma> 8
    <init_list> ::= 62 <init> <init_list> | ε
    <is_comma> ::= 62 | ε
    <struct_declr> ::= 87 0 <struct_content> 9
    <struct_content> ::= 7 <member_declr> <member_list> 8 | ε
    <member_declr> ::= <type_list> <ident_declr> 9
    <member_list> ::= <member_declr> <member_list> | ε
    <for_init> ::= <var_declr> | <exp> 9 | 9
    <for_exp> ::= <exp> | ε
    <exp> ::= <cast_unary_exp> | <exp> <binary_op> <exp> | <exp> 51 <exp> 52 <exp>
    <cast_unary_exp> ::= <unary_exp> | 5 <type_list> <cast_declr> 6 <cast_unary_exp>
    <unary_exp> ::= <unary_op> <cast_unary_exp> | 16 <cast_unary_exp> | 19 <cast_unary_exp> | <factor> | 85 <sizeof_exp>
    <array_exp> ::= 77 <exp> 78 <postfix> | ε
    <sizeof_exp> ::= <unary_exp> | 5 <type_list> <cast_declr> 6
    <factor> ::= <num> <array_exp> | 0 <postfix> | 5 <exp> 6 <postfix> | 83 <string_list> <array_exp>
    <string_list> ::= 83 <string_list> | ε
    <cast_declr> ::= 16 <cast_declr> | 5 <cast_declr> 6 <array> | <array>
    <postfix> ::= 13 <postfix> | 44 <postfix> | 5 <arg_list> 6 <postfix> | <array_exp> | <dot> | <arrow> | ε
    <arg_list> ::= <exp> <arg> | ε
    <arg> ::= 62 <exp> <arg> | ε
    <dot> ::= 88 0 <postfix>
    <arrow> ::= 89 0 <postfix>
    <num> ::= 1 | 65 | 68 | 69 | 82
    <unary_op> ::= 10 | 11 | 24 | 13 | 44
    <binary_op> ::= 11 | 14 | 16 | 17 | 18 | 19 | 20 | 21 | 22 | 23
                    25 | 26 | 27 | 28 | 29 | 30 | 31 | 32 | 33
                    34 | 35 | 36 | 37 | 38 | 39 | 40 | 41 | 42 | 43

    ---

    FIRST(<program>) = {2, 3, 63, 64, 66, 67, 70, 71, 81, 87, ε}
	FIRST(<func_declr>) = {2, 3, 63, 64, 66, 67, 70, 71, 81, 87}
	FIRST(<specifier_list>) = {2, 3, 63, 64, 66, 67, 70, 71, 81, 87}
	FIRST(<specifier>) = {2, 3, 63, 64, 66, 67, 70, 71, 81, 87}
	FIRST(<specifier_multi>) = {2, 3, 63, 64, 66, 67, 70, 71, 81, 87, ε}
	FIRST(<type>) = {2, 3, 66, 67, 70, 71, 81, 87}
	FIRST(<ident_declr>) = {0, 5, 16}
	FIRST(<ident_backside>) = {0, 5}
	FIRST(<ident_main>) = {0, 5}
	FIRST(<array>) = {77, ε}
	FIRST(<param_list>) = {2, 3, 66, 67, 70, 71, 81, 87}
	FIRST(<param_multi>) = {62, ε}
	FIRST(<type_list>) = {2, 3, 66, 67, 70, 71, 81, 87}
	FIRST(<type_multi>) = {2, 3, 66, 67, 70, 71, 81, 87, ε}
	FIRST(<func_content>) = {7, 9}
	FIRST(<block>) = {7}
	FIRST(<instr_list>) = {0, 1, 2, 3, 4, 5, 7, 9, 10, 11, 13, 16, 19, 24, 44, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87, ε}
	FIRST(<instr>) = {0, 1, 2, 3, 4, 5, 7, 9, 10, 11, 13, 16, 19, 24, 44, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FIRST(<content>) = {0, 1, 4, 5, 7, 9, 10, 11, 13, 16, 19, 24, 44, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 65, 68, 69, 82, 83, 85}
	FIRST(<return_exp>) = {0, 1, 5, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85, ε}
	FIRST(<else>) = {50, ε}
	FIRST(<label>) = {0}
	FIRST(<declr>) = {2, 3, 63, 64, 66, 67, 70, 71, 81, 87}
	FIRST(<var_declr>) = {2, 3, 63, 64, 66, 67, 70, 71, 81, 87}
	FIRST(<assign>) = {33, ε}
	FIRST(<init>) = {0, 1, 5, 7, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85}
	FIRST(<init_list>) = {62, ε}
	FIRST(<is_comma>) = {62, ε}
	FIRST(<struct_declr>) = {87}
	FIRST(<struct_content>) = {7, ε}
	FIRST(<member_declr>) = {2, 3, 66, 67, 70, 71, 81, 87}
	FIRST(<member_list>) = {2, 3, 66, 67, 70, 71, 81, 87, ε}
	FIRST(<for_init>) = {0, 1, 2, 3, 5, 9, 10, 11, 13, 16, 19, 24, 44, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FIRST(<for_exp>) = {0, 1, 5, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85, ε}
	FIRST(<exp>) = {0, 1, 5, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85}
	FIRST(<cast_unary_exp>) = {0, 1, 5, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85}
	FIRST(<unary_exp>) = {0, 1, 5, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85}
	FIRST(<array_exp>) = {77, ε}
	FIRST(<sizeof_exp>) = {0, 1, 5, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85}
	FIRST(<factor>) = {0, 1, 5, 65, 68, 69, 82, 83}
	FIRST(<string_list>) = {83, ε}
	FIRST(<cast_declr>) = {5, 16, 77, ε}
	FIRST(<postfix>) = {5, 13, 44, 77, 88, 89, ε}
	FIRST(<arg_list>) = {0, 1, 5, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85, ε}
	FIRST(<arg>) = {62, ε}
	FIRST(<dot>) = {88}
	FIRST(<arrow>) = {89}
	FIRST(<num>) = {1, 65, 68, 69, 82}
	FIRST(<unary_op>) = {10, 11, 13, 24, 44}
	FIRST(<binary_op>) = {11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43}

	FOLLOW(<program>) = {$}
	FOLLOW(<func_declr>) = {$, 0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<specifier_list>) = {0, 5, 16}
	FOLLOW(<specifier>) = {0, 2, 3, 5, 16, 63, 64, 66, 67, 70, 71, 81, 87}
	FOLLOW(<specifier_multi>) = {0, 5, 16}
	FOLLOW(<type>) = {0, 2, 3, 5, 6, 16, 63, 64, 66, 67, 70, 71, 77, 81, 87}
	FOLLOW(<ident_declr>) = {6, 7, 9, 33, 62}
	FOLLOW(<ident_backside>) = {6, 7, 9, 33, 62}
	FOLLOW(<ident_main>) = {5, 6, 7, 9, 33, 62, 77}
	FOLLOW(<array>) = {6, 7, 9, 33, 62}
	FOLLOW(<param_list>) = {6}
	FOLLOW(<param_multi>) = {6}
	FOLLOW(<type_list>) = {0, 5, 6, 16, 77}
	FOLLOW(<type_multi>) = {0, 5, 6, 16, 77}
	FOLLOW(<func_content>) = {$, 0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<block>) = {$, 0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 50, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<instr_list>) = {8}
	FOLLOW(<instr>) = {0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<content>) = {0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 50, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<return_exp>) = {9}
	FOLLOW(<else>) = {0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 50, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<label>) = {0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 50, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<declr>) = {$, 0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<var_declr>) = {$, 0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<assign>) = {9}
	FOLLOW(<init>) = {8, 9, 62}
	FOLLOW(<init_list>) = {8, 62}
	FOLLOW(<is_comma>) = {8}
	FOLLOW(<struct_declr>) = {$, 0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 11, 13, 16, 19, 24, 44, 49, 53, 54, 55, 56, 57, 58, 59, 60, 61, 63, 64, 65, 66, 67, 68, 69, 70, 71, 81, 82, 83, 85, 87}
	FOLLOW(<struct_content>) = {9}
	FOLLOW(<member_declr>) = {2, 3, 8, 66, 67, 70, 71, 81, 87}
	FOLLOW(<member_list>) = {8}
	FOLLOW(<for_init>) = {0, 1, 5, 9, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85}
	FOLLOW(<for_exp>) = {6, 9}
	FOLLOW(<exp>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 78}
	FOLLOW(<cast_unary_exp>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 78}
	FOLLOW(<unary_exp>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 78}
	FOLLOW(<array_exp>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 78}
	FOLLOW(<sizeof_exp>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 78}
	FOLLOW(<factor>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 78}
	FOLLOW(<string_list>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 77, 78}
	FOLLOW(<cast_declr>) = {6}
	FOLLOW(<postfix>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 78}
	FOLLOW(<arg_list>) = {6}
	FOLLOW(<arg>) = {6}
	FOLLOW(<dot>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 78}
	FOLLOW(<arrow>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 78}
	FOLLOW(<num>) = {6, 8, 9, 11, 14, 16, 17, 18, 19, 20, 21, 22, 23, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 51, 52, 62, 77, 78}
	FOLLOW(<unary_op>) = {0, 1, 5, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85}
	FOLLOW(<binary_op>) = {0, 1, 5, 10, 11, 13, 16, 19, 24, 44, 65, 68, 69, 82, 83, 85}

    ---

    *** removed token list ***
    OPEN_PAREN
    CLOSE_PAREN
    OPEN_BRACE
    CLOSE_BRACE
    PN_SEMI

    *** ast rules ***
    <program> ::= <function>
    <function> ::= "KW_INT" IDENT "KW_VOID" <content>
    <content> ::= "KW_RETURN" <exp>
    <exp> ::= NUM_INT | <unary_op> <exp> | <binary_op> <exp> <exp>
    <unary_op> ::= "OP_TILDE" | "OP_NEG"

*/



#include "gisa_compiler.h"



int symbolCount;
Lexeme nextSymbol;

int token_type[1024];          // 읽어온 lexeme들의 타입을 저장. 
int token_value[1024];          // 읽어온 lexeme들의 값을 저장. 
int cur_line = 0;


static const int priority_table[52] = {
    [OP_ADD] = 90,
    [OP_MINUS] = 90,
    [OP_MUL] = 100,
    [OP_DIV] = 100,
    [OP_MOD] = 100,
    [OP_AND] = 50,
    [OP_OR] = 30,
    [OP_XOR] = 40,
    [OP_SHL] = 80,
    [OP_ASR] = 80,
    [OP_LOGIC_AND] = 20,
    [OP_LOGIC_OR] = 15,
    [OP_EQ] = 60,
    [OP_NE] = 60,
    [OP_LT] = 70,
    [OP_GT] = 70,
    [OP_LE] = 70,
    [OP_GE] = 70,
    [OP_ASSIGN] = 5,
    [OP_ADDEQ] = 5,
    [OP_SUBEQ] = 5,
    [OP_MULEQ] = 5,
    [OP_DIVEQ] = 5,
    [OP_MODEQ] = 5,
    [OP_ANDEQ] = 5,
    [OP_OREQ] = 5,
    [OP_XOREQ] = 5,
    [OP_SHLEQ] = 5,
    [OP_ASREQ] = 5,
    [OP_QUESTION] = 10
};

int first(int input_token, int nt_set);
int follow(int input_token, int nt_set);
Node * p_nt_program(Lexer_result lex_input);
Node * p_nt_func_declr(Lexer_result lex_input);
Node * p_nt_specifier_list_calling(Lexer_result lex_input);
void finding_static(Node * node, Node * is_static);
void finding_extern(Node * node, Node * is_static);
void type_placing_checking(Node * x1);
Node * p_nt_specifier_list(Lexer_result lex_input);
Node * p_nt_specifier(Lexer_result lex_input);
Node * p_nt_specifier_multi(Lexer_result lex_input);
Node * p_nt_type(Lexer_result lex_input);
Node * p_nt_ident_declr(Lexer_result lex_input);
Node * p_nt_ident_backside(Lexer_result lex_input);
Node * p_nt_ident_main(Lexer_result lex_input);
Node * p_nt_array(Lexer_result lex_input);
Node * p_nt_param_list(Lexer_result lex_input);
Node * p_nt_param_multi(Lexer_result lex_input);
Node * p_nt_type_list_calling(Lexer_result lex_input);
Node * p_nt_type_list(Lexer_result lex_input);
Node * p_nt_type_multi(Lexer_result lex_input);
Node * p_nt_func_content(Lexer_result lex_input, int adding_return_node);
Node * p_nt_block(Lexer_result lex_input);
Node * p_nt_instr_list(Lexer_result lex_input);
Node * p_nt_instr(Lexer_result lex_input);
Node * p_nt_content(Lexer_result lex_input);
Node * p_nt_return_exp(Lexer_result lex_input);
Node * p_nt_else(Lexer_result lex_input);
Node * p_nt_label(Lexer_result lex_input);
void specifier_declr_setting (Node * spec, Node * declr);
Node * p_nt_declr(Lexer_result lex_input);
Node * p_nt_var_declr(Lexer_result lex_input);
Node * p_nt_assign(Lexer_result lex_input);
Node * p_nt_init(Lexer_result lex_input);
Node * p_nt_init_list(Lexer_result lex_input);
Node * p_nt_is_comma(Lexer_result lex_input);
Node * p_nt_struct_declr(Lexer_result lex_input);
Node * p_nt_struct_content(Lexer_result lex_input);
Node * p_nt_member_declr(Lexer_result lex_input);
Node * p_nt_member_list(Lexer_result lex_input);
Node * p_nt_for_init(Lexer_result lex_input);
Node * p_nt_for_exp(Lexer_result lex_input);
Node * p_nt_exp(Lexer_result lex_input, int min_priority);
Node * p_nt_cast_unary_exp(Lexer_result lex_input);
Node * p_nt_unary_exp(Lexer_result lex_input);
Node * p_nt_array_exp(Lexer_result lex_input);
Node * p_nt_sizeof_exp(Lexer_result lex_input);
Node * p_nt_factor(Lexer_result lex_input);
Node * p_nt_string_list(Lexer_result lex_input);
char * string_escape_remover(char * escape_string);
Node * p_nt_cast_declr(Lexer_result lex_input);
Node * p_nt_postfix(Lexer_result lex_input);
Node * p_nt_arg_list(Lexer_result lex_input);
Node * p_nt_arg(Lexer_result lex_input);
Node * p_nt_dot(Lexer_result lex_input);
Node * p_nt_arrow(Lexer_result lex_input);
Node * p_nt_num(Lexer_result lex_input);
Node * p_nt_unary_op(Lexer_result lex_input);
Node * p_nt_binary_op(Lexer_result lex_input);



void get_nextSymbol(Lexer_result lex_input){
    nextSymbol = lex_input.lexeme_list[symbolCount];
    printf("next symbol: %d\n", nextSymbol.token_number);
    symbolCount++;
    //printf("SymbolCount = %d, token_count = %d\n", symbolCount, lex_input.lexeme_count);
    if (symbolCount > (lex_input.lexeme_count + 1)) {
        printf("Parse Error: 제공된 lexeme보다 많은 symbol을 호출하고 있습니다.\n");
        exit(1);
    }
}

Lexeme peek(Lexer_result lex_input, int peeking_level){
    Lexeme nnSymbol = lex_input.lexeme_list[symbolCount + peeking_level - 1];
    printf("peek symbol: %d\n", nnSymbol.token_number);
    return nnSymbol;
}

void error(int predLex, Lexeme givenLex){
    printf("Parse Error: token number %d인 lexeme가 주어져야 할 차례지만, 제공된 lexeme는 <%d, %d>입니다.\n", predLex, givenLex.token_number, givenLex.token_value);//: %d번 lexeme <%d, %d>를 파싱하는 과정에서 에러 발생");
    exit(1);
}

int first(int input_token, int nt_set){
    switch(nt_set){
        case NT_PROGRAM:
            return (input_token == 2 || input_token == 3 || input_token == 63 || input_token == 64 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_FUNC_DECLR:
            return (input_token == 2 || input_token == 3 || input_token == 63 || input_token == 64 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_SPECIFIER_LIST:
            return (input_token == 2 || input_token == 3 || input_token == 63 || input_token == 64 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_SPECIFIER:
            return (input_token == 2 || input_token == 3 || input_token == 63 || input_token == 64 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_SPECIFIER_MULTI:
            return (input_token == 2 || input_token == 3 || input_token == 63 || input_token == 64 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_TYPE:
            return (input_token == 2 || input_token == 3 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_IDENT_DECLR:
            return (input_token == 0 || input_token == 5 || input_token == 16);

        case NT_IDENT_BACKSIDE:
            return (input_token == 0 || input_token == 5);

        case NT_IDENT_MAIN:
            return (input_token == 0 || input_token == 5);

        case NT_ARRAY:
            return (input_token == 77);

        case NT_PARAM_LIST:
            return (input_token == 2 || input_token == 3 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_PARAM_MULTI:
            return (input_token == 62);

        case NT_TYPE_LIST:
            return (input_token == 2 || input_token == 3 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_TYPE_MULTI:
            return (input_token == 2 || input_token == 3 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_FUNC_CONTENT:
            return (input_token == 7 || input_token == 9);

        case NT_BLOCK:
            return (input_token == 7);

        case NT_INSTR_LIST:
            return (input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_INSTR:
            return (input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_CONTENT:
            return (input_token == 0 || input_token == 1 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_RETURN_EXP:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_ELSE:
            return (input_token == 50);

        case NT_LABEL:
            return (input_token == 0);

        case NT_DECLR:
            return (input_token == 2 || input_token == 3 || input_token == 63 || input_token == 64 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_VAR_DECLR:
            return (input_token == 2 || input_token == 3 || input_token == 63 || input_token == 64 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_ASSIGN:
            return (input_token == 33);

        case NT_INIT:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 7 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_INIT_LIST:
            return (input_token == 62);

        case NT_IS_COMMA:
            return (input_token == 62);

        case NT_STRUCT_DECLR:
            return (input_token == 87);

        case NT_STRUCT_CONTENT:
            return (input_token == 7);

        case NT_MEMBER_DECLR:
            return (input_token == 2 || input_token == 3 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_MEMBER_LIST:
            return (input_token == 2 || input_token == 3 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_FOR_INIT:
            return (input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 5 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_FOR_EXP:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_EXP:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_CAST_UNARY_EXP:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_UNARY_EXP:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_ARRAY_EXP:
            return (input_token == 77);

        case NT_SIZEOF_EXP:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_FACTOR:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83);

        case NT_STRING_LIST:
            return (input_token == 83);

        case NT_CAST_DECLR:
            return (input_token == 5 || input_token == 16 || input_token == 77);

        case NT_POSTFIX:
            return (input_token == 5 || input_token == 13 || input_token == 44 || input_token == 77 || input_token == 88 || input_token == 89);

        case NT_ARG_LIST:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_ARG:
            return (input_token == 62);

        case NT_DOT:
            return (input_token == 88);

        case NT_ARROW:
            return (input_token == 89);

        case NT_NUM:
            return (input_token == 1 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82);

        case NT_UNARY_OP:
            return (input_token == 10 || input_token == 11 || input_token == 13 || input_token == 24 || input_token == 44);

        case NT_BINARY_OP:
            return (input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43);

        default:
            printf("오류: 존재하지 않는 Non-Terminal에 대한 First를 요구하고 있습니다. 요구하는 First: %d\n", nt_set);
            exit(1);

    }
}

int follow(int input_token, int nt_set){
    switch(nt_set){
        case NT_PROGRAM:
            return (input_token == 999);

        case NT_FUNC_DECLR:
            return (input_token == 999 || input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_SPECIFIER_LIST:
            return (input_token == 0 || input_token == 5 || input_token == 16);

        case NT_SPECIFIER:
            return (input_token == 0 || input_token == 2 || input_token == 3 || input_token == 5 || input_token == 16 || input_token == 63 || input_token == 64 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_SPECIFIER_MULTI:
            return (input_token == 0 || input_token == 5 || input_token == 16);

        case NT_TYPE:
            return (input_token == 0 || input_token == 2 || input_token == 3 || input_token == 5 || input_token == 6 || input_token == 16 || input_token == 63 || input_token == 64 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 77 || input_token == 81 || input_token == 87);

        case NT_IDENT_DECLR:
            return (input_token == 6 || input_token == 7 || input_token == 9 || input_token == 33 || input_token == 62);

        case NT_IDENT_BACKSIDE:
            return (input_token == 6 || input_token == 7 || input_token == 9 || input_token == 33 || input_token == 62);

        case NT_IDENT_MAIN:
            return (input_token == 5 || input_token == 6 || input_token == 7 || input_token == 9 || input_token == 33 || input_token == 62 || input_token == 77);

        case NT_ARRAY:
            return (input_token == 6 || input_token == 7 || input_token == 9 || input_token == 33 || input_token == 62);

        case NT_PARAM_LIST:
            return (input_token == 6);

        case NT_PARAM_MULTI:
            return (input_token == 6);

        case NT_TYPE_LIST:
            return (input_token == 0 || input_token == 5 || input_token == 6 || input_token == 16 || input_token == 77);

        case NT_TYPE_MULTI:
            return (input_token == 0 || input_token == 5 || input_token == 6 || input_token == 16 || input_token == 77);

        case NT_FUNC_CONTENT:
            return (input_token == 999 || input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_BLOCK:
            return (input_token == 999 || input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 50 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_INSTR_LIST:
            return (input_token == 8);

        case NT_INSTR:
            return (input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_CONTENT:
            return (input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 50 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_RETURN_EXP:
            return (input_token == 9);

        case NT_ELSE:
            return (input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 50 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_LABEL:
            return (input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 50 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_DECLR:
            return (input_token == 999 || input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_VAR_DECLR:
            return (input_token == 999 || input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_ASSIGN:
            return (input_token == 9);

        case NT_INIT:
            return (input_token == 8 || input_token == 9 || input_token == 62);

        case NT_INIT_LIST:
            return (input_token == 8 || input_token == 62);

        case NT_IS_COMMA:
            return (input_token == 8);

        case NT_STRUCT_DECLR:
            return (input_token == 999 || input_token == 0 || input_token == 1 || input_token == 2 || input_token == 3 || input_token == 4 || input_token == 5 || input_token == 7 || input_token == 8 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 49 || input_token == 53 || input_token == 54 || input_token == 55 || input_token == 56 || input_token == 57 || input_token == 58 || input_token == 59 || input_token == 60 || input_token == 61 || input_token == 63 || input_token == 64 || input_token == 65 || input_token == 66 || input_token == 67 || input_token == 68 || input_token == 69 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 82 || input_token == 83 || input_token == 85 || input_token == 87);

        case NT_STRUCT_CONTENT:
            return (input_token == 9);

        case NT_MEMBER_DECLR:
            return (input_token == 2 || input_token == 3 || input_token == 8 || input_token == 66 || input_token == 67 || input_token == 70 || input_token == 71 || input_token == 81 || input_token == 87);

        case NT_MEMBER_LIST:
            return (input_token == 8);

        case NT_FOR_INIT:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 9 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_FOR_EXP:
            return (input_token == 6 || input_token == 9);

        case NT_EXP:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 78);

        case NT_CAST_UNARY_EXP:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 78);

        case NT_UNARY_EXP:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 78);

        case NT_ARRAY_EXP:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 78);

        case NT_SIZEOF_EXP:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 78);

        case NT_FACTOR:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 78);

        case NT_STRING_LIST:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 77 || input_token == 78);

        case NT_CAST_DECLR:
            return (input_token == 6);

        case NT_POSTFIX:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 78);

        case NT_ARG_LIST:
            return (input_token == 6);

        case NT_ARG:
            return (input_token == 6);

        case NT_DOT:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 78);

        case NT_ARROW:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 78);

        case NT_NUM:
            return (input_token == 6 || input_token == 8 || input_token == 9 || input_token == 11 || input_token == 14 || input_token == 16 || input_token == 17 || input_token == 18 || input_token == 19 || input_token == 20 || input_token == 21 || input_token == 22 || input_token == 23 || input_token == 25 || input_token == 26 || input_token == 27 || input_token == 28 || input_token == 29 || input_token == 30 || input_token == 31 || input_token == 32 || input_token == 33 || input_token == 34 || input_token == 35 || input_token == 36 || input_token == 37 || input_token == 38 || input_token == 39 || input_token == 40 || input_token == 41 || input_token == 42 || input_token == 43 || input_token == 51 || input_token == 52 || input_token == 62 || input_token == 77 || input_token == 78);

        case NT_UNARY_OP:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        case NT_BINARY_OP:
            return (input_token == 0 || input_token == 1 || input_token == 5 || input_token == 10 || input_token == 11 || input_token == 13 || input_token == 16 || input_token == 19 || input_token == 24 || input_token == 44 || input_token == 65 || input_token == 68 || input_token == 69 || input_token == 82 || input_token == 83 || input_token == 85);

        default:
            printf("오류: 존재하지 않는 Non-Terminal에 대한 Follow를 요구하고 있습니다. 요구하는 Follow: %d\n", nt_set);
            exit(1);

    }
}

Node * p_terminal(Lexer_result lex_input, int term_num){
    if (nextSymbol.token_number == term_num){
        printf("parsing: %d\n", term_num);

        Node * n = node_maker(NULL, NULL, nextSymbol.token_number, nextSymbol.token_value);

        get_nextSymbol(lex_input);

        return n;
    }
    else error(term_num, nextSymbol);
}

Node * p_t_OP_MINUS(Lexer_result lex_input, int term_num){
    Node * n;

    if (term_num == OP_NEG && nextSymbol.token_number == OP_MINUS){
        printf("parsing: OP_NEG\n");
        n = node_maker(NULL, NULL, OP_NEG, nextSymbol.token_value);

    } else if (term_num == OP_SUB && nextSymbol.token_number == OP_MINUS){
        printf("parsing: OP_SUB\n");
        n = node_maker(NULL, NULL, OP_SUB, nextSymbol.token_value);

    } else error(term_num, nextSymbol);

    get_nextSymbol(lex_input);

    return n;
}

Node * p_t_OP_INCRE_DECRE(Lexer_result lex_input, int term_num){    // term_num 0: PRE, 1: POST
    Node * n;

    if (term_num == 0 && nextSymbol.token_number == OP_INCREMENT){
        printf("parsing: OP_PRE_INCRE\n");
        n = node_maker(NULL, NULL, OP_PRE_INCRE, nextSymbol.token_value);

    } else if (term_num == 1 && nextSymbol.token_number == OP_INCREMENT){
        printf("parsing: OP_POST_INCRE\n");
        n = node_maker(NULL, NULL, OP_POST_INCRE, nextSymbol.token_value);

    } else if (term_num == 0 && nextSymbol.token_number == OP_DECREMENT){
        printf("parsing: OP_PRE_DECRE\n");
        n = node_maker(NULL, NULL, OP_PRE_DECRE, nextSymbol.token_value);

    } else if (term_num == 1 && nextSymbol.token_number == OP_DECREMENT){
        printf("parsing: OP_POST_DECRE\n");
        n = node_maker(NULL, NULL, OP_POST_DECRE, nextSymbol.token_value);

    } else {
        printf("Parse Error: token number Increment/Decrement OP인 lexeme가 주어져야 할 차례지만, 제공된 lexeme는 <%d, %d>입니다.\n", nextSymbol.token_number, nextSymbol.token_value);
        exit(1);
    }

    get_nextSymbol(lex_input);

    return n;
}






Node * p_nt_program(Lexer_result lex_input){    //     <program> ::= <declr> <program> | ε
    if (first(nextSymbol.token_number, NT_DECLR)) {
        printf("parsing: nt_program->nt_declr\n");
        Node * x1 = p_nt_declr(lex_input);
        Node * x2 = p_nt_program(lex_input);

        x1->brother = x2;
        
        return x1;
    } else if (follow(nextSymbol.token_number, NT_PROGRAM)) {
        printf("parsing: nt_program_null\n");
        Node * n = NULL;

        return n;
    } else error(2, nextSymbol);
}

/*Node * p_nt_func_declr(Lexer_result lex_input){   // <func_declr> ::= <specifier_list> IDENT "OPEN_PAREN" <param_list> "CLOSE_PAREN" <func_content>
    if (nextSymbol.token_number == OPEN_PAREN) {
        printf("parsing: nt_func_declr\n");
        Node * x3 = p_terminal(lex_input, OPEN_PAREN);
        Node * x4 = p_nt_param_list(lex_input);
        Node * x5 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x6 = p_nt_func_content(lex_input);

        x4->brother = x6;
        
        free(x3);
        free(x5);

        return x4;
    } else error(2, nextSymbol);
}*/

Node * p_nt_specifier_list_calling(Lexer_result lex_input) {
    if (first(nextSymbol.token_number, NT_SPECIFIER)) {
        printf("parsing: nt_specifier_list_covering\n");
        Node * x1 = p_nt_specifier_list(lex_input);
        Node * x1_covering = node_maker(NULL, x1, NT_SPECIFIER_LIST, 0);

        Node * is_static = node_maker(NULL, NULL, KW_STATIC, 0);
        Node * is_extern = node_maker(NULL, NULL, KW_EXTERN, 0);
        printf("IDENT의 STATIC이 정상적으로 사용되었는지 확인합니다.\n");
        finding_static(x1_covering, is_static);
        x1 = x1_covering->brother;
        printf("IDENT의 STATIC이 정상적으로 사용되었습니다. 사용 횟수: %d\n", is_static->token.token_value);
        
        printf("IDENT의 EXTERN이 정상적으로 사용되었는지 확인합니다.\n");
        finding_extern(x1_covering, is_extern);
        x1 = x1_covering->brother;
        if (is_static->token.token_value && is_extern->token.token_value) {
            printf ("ERROR: 하나의 선언에 STATIC과 EXTERN이 모두 포함되어 있습니다. 종료합니다.\n");
            exit(1);
        }
        printf("IDENT의 EXTERN이 정상적으로 사용되었습니다. 사용 횟수: %d\n", is_extern->token.token_value);

        if (x1 == NULL) {
            printf("ERROR: 타입이 발견되지 않았습니다. 종료합니다.\n");
            exit(1);
        } else {
            printf("IDENT의 타입이 존재합니다. 계속 진행합니다.\n");
            type_placing_checking(x1);
        }

        is_static->brother = is_extern;
        is_extern->brother = x1;
        
        Node * n = node_maker(is_static, NULL, NT_SPECIFIER_LIST, 0);

        free(x1_covering);

        return n;
    } else error(2, nextSymbol);
}

void finding_static(Node * node, Node * is_static) {    // type를 확장해 type tree에 son이 나오게 된다면, son 탐색 추가해야 함.
    if (node->brother != NULL) {
        printf("노드 브라더 넘버: %d\n", node->brother->token.token_number);
        if (node->brother->token.token_number == KW_STATIC) {
            printf("STATIC KEYWORD가 발견되었습니다. 정상 사용인지 확인합니다.\n");
            if (is_static->token.token_value == 0) {
                is_static->token.token_value = 1;
                if (node->brother->brother == NULL) {
                    free(node->brother);
                    node->brother = NULL;
                } else {
                    Node * static_brother = node->brother->brother;
                    free(node->brother);
                    node->brother = static_brother;
                    finding_static(node, is_static);
                }
            } else {
                printf("ERROR: 두 개 이상의 static keyword가 발견되었습니다. 종료합니다.\n");
                exit(1);
            }
        } else {
            finding_static(node->brother, is_static);
        };
    }    
}

void finding_extern(Node * node, Node * is_extern) {    // type를 확장해 type tree에 son이 나오게 된다면, son 탐색 추가해야 함.
    if (node->brother != NULL) {
        if (node->brother->token.token_number == KW_EXTERN) {
            if (is_extern->token.token_value == 0) {
                is_extern->token.token_value = 1;
                if (node->brother->brother == NULL) {
                    free(node->brother);
                    node->brother = NULL;
                } else {
                    Node * extern_brother = node->brother->brother;
                    free(node->brother);
                    node->brother = extern_brother;
                    finding_extern(node, is_extern);
                }
            } else {
                printf("ERROR: 두 개 이상의 extern keyword가 발견되었습니다. 종료합니다.\n");
                exit(1);
            }
        } else {
            finding_extern(node->brother, is_extern);
        };
    }    
}

void type_placing_checking(Node * x1) {
    int count_int = 0;
    int count_long = 0;
    int count_short = 0;
    int count_char = 0;
    int count_signed = 0;
    int count_unsigned = 0;
    int count_void = 0;
    int count_struct = 0;
    Node * struct_name = NULL;

    Node * checking_x1 = x1;
    while (checking_x1 != NULL) {
        if (checking_x1->token.token_number == KW_INT) count_int++;
        else if (checking_x1->token.token_number == KW_LONG) count_long++;
        else if (checking_x1->token.token_number == KW_SHORT) count_short++;
        else if (checking_x1->token.token_number == KW_CHAR) count_char++;
        else if (checking_x1->token.token_number == KW_SIGNED) count_signed++;
        else if (checking_x1->token.token_number == KW_UNSIGNED) count_unsigned++;
        else if (checking_x1->token.token_number == KW_VOID) count_void++;
        else if (checking_x1->token.token_number == KW_STRUCT) {
            count_struct++;
            struct_name = checking_x1->son;
            checking_x1->son = NULL;
        }
        
        checking_x1 = checking_x1->brother;   // x1이 son에 다른 타입을 가지게 될 수 있게 된다면 수정해야 함.
    }

    if (count_int >= 2 || count_long >= 2 || count_short >= 2 ||  count_char >= 2 || count_signed >= 2 || count_unsigned >= 2 || count_void >= 2) {
        printf("ERROR: 잘못된 타입 배치가 이루어졌습니다. 같은 지정자가 두 번 이상 사용되었습니다. 종료합니다.\n");
        bin_tree_printer(x1);
        exit(1);
    } else if (count_signed >= 1 && count_unsigned >= 1) {
        printf("ERROR: 잘못된 타입 배치가 이루어졌습니다. signed와 unsigned가 모두 사용되었습니다. 종료합니다.\n");
        bin_tree_printer(x1);
        exit(1);
    } else if (count_long >= 1 && count_short >= 1) {
        printf("ERROR: 잘못된 타입 배치가 이루어졌습니다. long과 short가 모두 사용되었습니다. 종료합니다.\n");
        bin_tree_printer(x1);
        exit(1);
    } else if (count_char >= 1 && (count_int >= 1 || count_long >= 1 || count_short >= 1)) {
        printf("ERROR: 잘못된 타입 배치가 이루어졌습니다. char가 다른 타입과 함께 사용되었습니다. 종료합니다.\n");
        bin_tree_printer(x1);
        exit(1);
    } else if (count_void >= 1 && (count_int >= 1 || count_long >= 1 || count_short >= 1 || count_char >= 1 || count_signed >= 1 || count_unsigned >= 1 || count_struct >= 1)) {
        printf("ERROR: 잘못된 타입 배치가 이루어졌습니다. void가 다른 타입 지정자 함께 사용되었습니다. 종료합니다.\n");
        bin_tree_printer(x1);
        exit(1);
    } else if (count_struct >= 1 && (count_int >= 1 || count_long >= 1 || count_short >= 1 || count_char >= 1 || count_signed >= 1 || count_unsigned >= 1 || count_void >= 1)) {
        printf("ERROR: 잘못된 타입 배치가 이루어졌습니다. 구조체가 다른 타입 지정자 함께 사용되었습니다. 종료합니다.\n");
        bin_tree_printer(x1);
        exit(1);
    }

    if (x1->son != NULL) tree_malloc_cleaner(x1->son);
    if (x1->brother != NULL) tree_malloc_cleaner(x1->brother);
    
    if (count_void) {
        x1->token.token_number = KW_VOID;
        x1->token.token_value = 0;
    } else if (count_struct) {
        x1->token.token_number = KW_STRUCT;
        x1->token.token_value = struct_name->token.token_value;
        free(struct_name);
    } else if (count_char) {
        if (count_unsigned) {
            x1->token.token_number = KW_UNSIGNED;
            x1->token.token_value = 0;
        } else if (count_signed) {
            x1->token.token_number = KW_SIGNED;
            x1->token.token_value = 0;
        } else {
            x1->token.token_number = KW_NOSIGN;
            x1->token.token_value = 0;
        } 
        x1->brother = node_maker(NULL, NULL, KW_CHAR, 0);
    } else if (count_unsigned) {
        x1->token.token_number = KW_UNSIGNED;
        x1->token.token_value = 0;

        if (count_long) {
            x1->brother = node_maker(NULL, NULL, KW_LONG, 0);
        } else if (count_short) {
            x1->brother = node_maker(NULL, NULL, KW_SHORT, 0);
        } else {
            x1->brother = node_maker(NULL, NULL, KW_INT, 0);
        }
    } else {
        x1->token.token_number = KW_SIGNED;
        x1->token.token_value = 0;

        if (count_long) {
            x1->brother = node_maker(NULL, NULL, KW_LONG, 0);
        } else if (count_short) {
            x1->brother = node_maker(NULL, NULL, KW_SHORT, 0);
        } else {
            x1->brother = node_maker(NULL, NULL, KW_INT, 0);
        }
    }


}

Node * p_nt_specifier_list(Lexer_result lex_input) {    // <specifier_list> ::= <specifier> <specifier_multi>
    if (first(nextSymbol.token_number, NT_SPECIFIER)) {
        printf("parsing: nt_specifier_list->nt_specifier\n");
        Node * x1 = p_nt_specifier(lex_input);
        Node * x2 = p_nt_specifier_multi(lex_input);

        x1->brother = x2;
        
        return x1;
    } else error(2, nextSymbol);
}

Node * p_nt_specifier(Lexer_result lex_input) { // <specifier> ::= "int" | "long" | "static" | "extern"
    if (first(nextSymbol.token_number, NT_TYPE)) {
        printf("parsing: nt_specifier->nt_type\n");
        Node * x1 = p_nt_type(lex_input);
        
        return x1;
    } else if (nextSymbol.token_number == KW_STATIC) {
        printf("parsing: nt_specifier->kw_static\n");
        Node * x1 = p_terminal(lex_input, KW_STATIC);
        
        return x1;
    } else if (nextSymbol.token_number == KW_EXTERN) {
        printf("parsing: nt_specifier->kw_extern\n");
        Node * x1 = p_terminal(lex_input, KW_EXTERN);
        
        return x1;
    } else error(2, nextSymbol);
}

Node * p_nt_specifier_multi(Lexer_result lex_input) {   // <specifier_multi> ::= <specifier_list> | ε
    if (first(nextSymbol.token_number, NT_SPECIFIER_LIST)) {
        printf("parsing: nt_specifier_multi->nt_specifier_list\n");
        Node * x1 = p_nt_specifier_list(lex_input);
        
        return x1;
    } else if (follow(nextSymbol.token_number, NT_SPECIFIER_MULTI)) {
        printf("parsing: nt_specifier_multi_null\n");
        Node * n = NULL;

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_type(Lexer_result lex_input){      // <p_nt_type> ::= "KW_INT" | "KW_LONG" | "KW_SHORT" | "KW_CHAR" | "KW_SIGNED" | "KW_UNSIGNED"
    if (nextSymbol.token_number == KW_INT) {
        printf("parsing: nt_type->kw_int\n");
        Node * x1 = p_terminal(lex_input, KW_INT);

        return x1;
    } else if (nextSymbol.token_number == KW_LONG) {
        printf("parsing: nt_type->kw_long\n");
        Node * x1 = p_terminal(lex_input, KW_LONG);

        return x1;
    } else if (nextSymbol.token_number == KW_SHORT) {
        printf("parsing: nt_type->kw_short\n");
        Node * x1 = p_terminal(lex_input, KW_SHORT);

        return x1;
    } else if (nextSymbol.token_number == KW_CHAR) {
        printf("parsing: nt_type->kw_char\n");
        Node * x1 = p_terminal(lex_input, KW_CHAR);

        return x1;
    } else if (nextSymbol.token_number == KW_SIGNED) {
        printf("parsing: nt_type->kw_signed\n");
        Node * x1 = p_terminal(lex_input, KW_SIGNED);

        return x1;
    } else if (nextSymbol.token_number == KW_UNSIGNED) {
        printf("parsing: nt_type->kw_unsigned\n");
        Node * x1 = p_terminal(lex_input, KW_UNSIGNED);

        return x1;
    } else if (nextSymbol.token_number == KW_VOID) {
        printf("parsing: nt_type->kw_void\n");
        Node * x1 = p_terminal(lex_input, KW_VOID);

        return x1;
    } else if (nextSymbol.token_number == KW_STRUCT) {
        printf("parsing: nt_type->kw_struct\n");
        Node * x1 = p_terminal(lex_input, KW_STRUCT);
        Node * x2 = p_terminal(lex_input, IDENT);

        x1->son = x2;

        return x1;
    } else error(3, nextSymbol);
}

Node * p_nt_ident_declr(Lexer_result lex_input) {
    if (nextSymbol.token_number == OP_MUL) {
        Node * x1 = p_terminal(lex_input, OP_MUL);
        Node * x2 = p_nt_ident_declr(lex_input);

        x1->brother = x2;

        Node * n = node_maker(x1, NULL, NT_IDENT_DECLR, 0);

        return n;
    } else if (first(nextSymbol.token_number, NT_IDENT_BACKSIDE)) {
        Node * x1 = p_nt_ident_backside(lex_input);

        return x1;
    } else error(2, nextSymbol);
}

Node * p_nt_ident_backside(Lexer_result lex_input) {
    Node * x1 = p_nt_ident_main(lex_input);

    if (first(nextSymbol.token_number, NT_ARRAY)) {
        Node * x2 = p_nt_array(lex_input);

        x1->brother = x2;

        Node * n = node_maker(x1, NULL, NT_IDENT_BACKSIDE, 0);

        return n;
    } else if (nextSymbol.token_number == OPEN_PAREN && first(peek(lex_input, 1).token_number, NT_PARAM_LIST)) {
        Node * x2 = p_terminal(lex_input, OPEN_PAREN);
        Node * x3 = p_nt_param_list(lex_input);
        Node * x4 = p_terminal(lex_input, CLOSE_PAREN);

        free(x2);
        free(x4);

        x1->brother = x3;

        Node * n = node_maker(x1, NULL, NT_IDENT_BACKSIDE, 0);

        return n;
    } else if (follow(nextSymbol.token_number, NT_IDENT_MAIN)) {
        return x1;
    } else error(2, nextSymbol);
}

Node * p_nt_ident_main(Lexer_result lex_input) {
    if (nextSymbol.token_number == IDENT) {
        Node * x1 = p_terminal(lex_input, IDENT);
        
        return x1;
    } else if (nextSymbol.token_number == OPEN_PAREN) {
        Node * x1 = p_terminal(lex_input, OPEN_PAREN);
        Node * x2 = p_nt_ident_declr(lex_input);
        Node * x3 = p_terminal(lex_input, CLOSE_PAREN);

        free(x1);
        free(x3);

        Node * n = node_maker(x2, NULL, NT_IDENT_MAIN, 0);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_array(Lexer_result lex_input) {
    if (nextSymbol.token_number == OPEN_BRACK) {
        Node * x1 = p_terminal(lex_input, OPEN_BRACK);
        Node * x2 = p_nt_num(lex_input);
        Node * x3 = p_terminal(lex_input, CLOSE_BRACK);
        Node * x4 = p_nt_array(lex_input);

        x2->brother = x4;

        free(x1);
        free(x3);

        Node * n = node_maker(x2, NULL, NT_ARRAY, 0);

        return n;
    } else if (follow(nextSymbol.token_number, NT_ARRAY)) {
        return NULL;
    } else error(2, nextSymbol);
}

Node * p_nt_param_list(Lexer_result lex_input){    // <param_list> ::= "void" | <param> IDENT <param_multi>
    if (nextSymbol.token_number == KW_VOID && peek(lex_input, 1).token_number == CLOSE_PAREN) {
        printf("parsing: nt_param_list->kw_void\n");
        Node * x1 = p_terminal(lex_input, KW_VOID);
        x1->token.token_number = KW_NOPARAM;

        Node * param_node = node_maker(x1, NULL, NT_TYPE_LIST, 0);
        Node * param = node_maker(param_node, NULL, NT_PARAM, 0);
        Node * n = node_maker(param, NULL, NT_PARAM_LIST, 0);

        return n;
    } else if (first(nextSymbol.token_number, NT_TYPE)) {
        printf("parsing: nt_param_list->nt_param\n");
        Node * x1 = p_nt_type_list_calling(lex_input);
        Node * x2 = p_nt_ident_declr(lex_input);
        Node * x3 = p_nt_param_multi(lex_input);

        specifier_declr_setting(x1, x2);
        //x1->son->brother->brother = x1->brother;
        Node * param = node_maker(x1, x3, NT_PARAM, 0);
        //1->brother->brother = x3;
        tree_malloc_cleaner(x2);
        
        Node * n = node_maker(param, NULL, NT_PARAM_LIST, 0);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_param_multi(Lexer_result lex_input){    // <param_multi> ::= "," <param_type_list> IDENT <param_multi> | ε
    if (nextSymbol.token_number == PN_COMMA) {
        printf("parsing: nt_param_multi->pn_comma\n");
        Node * x1 = p_terminal(lex_input, PN_COMMA);
        Node * x2 = p_nt_type_list_calling(lex_input);
        Node * x3 = p_nt_ident_declr(lex_input);
        Node * x4 = p_nt_param_multi(lex_input);

        specifier_declr_setting(x2, x3);
        //x2->son->brother->brother = x2->brother;
        Node * param = node_maker(x2, x4, NT_PARAM, 0);
        //x2->brother->brother = x4;

        free(x1);
        tree_malloc_cleaner(x3);
        
        return param;
    } else if (follow(nextSymbol.token_number, NT_PARAM_MULTI)) {
        printf("parsing: nt_param_multi_null\n");
        Node * n = NULL;

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_type_list_calling(Lexer_result lex_input) {
    if (first(nextSymbol.token_number, NT_TYPE)) {
        printf("parsing: nt_type_list_covering\n");
        Node * x1 = p_nt_type_list(lex_input);

        if (x1 == NULL) {
            printf("ERROR: 타입이 발견되지 않았습니다. 종료합니다.\n");
            exit(1);
        } else {
            printf("IDENT의 타입이 존재합니다. 계속 진행합니다.\n");

            type_placing_checking(x1);

        }

        
        Node * n = node_maker(x1, NULL, NT_TYPE_LIST, 0);


        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_type_list(Lexer_result lex_input) {    // <p_nt_param_type_list> ::= <param_type> <param_type_multi>
    if (first(nextSymbol.token_number, NT_TYPE)) {
        printf("parsing: nt_type_list->nt_type\n");
        Node * x1 = p_nt_type(lex_input);
        Node * x2 = p_nt_type_multi(lex_input);

        x1->brother = x2;
        
        return x1;
    } else error(2, nextSymbol);
}

Node * p_nt_type_multi(Lexer_result lex_input) {   // <param_type_multi> ::= <param_type_list> | ε
    if (first(nextSymbol.token_number, NT_TYPE_LIST)) {
        printf("parsing: nt_type_multi->nt_type_list\n");
        Node * x1 = p_nt_type_list(lex_input);
        
        return x1;
    } else if (follow(nextSymbol.token_number, NT_TYPE_MULTI)) {
        printf("parsing: nt_type_multi_null\n");
        Node * n = NULL;

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_func_content(Lexer_result lex_input, int adding_return_node){      // <func_content> ::= <block> | "PN_SEMI"
    if (first(nextSymbol.token_number, NT_BLOCK)) {
        printf("parsing: nt_func_content->nt_block\n");
        Node * x1 = p_nt_block(lex_input);

        if (x1->son == NULL) {  // 빈 함수
            Node * content = node_maker(NULL, NULL, NT_CONTENT, 0);
            Node * ret;
            Node * zero;

            if (adding_return_node == 0) {
                ret = NULL;
                zero = NULL;
            } else if (adding_return_node == 1) {
                ret = node_maker(NULL, NULL, KW_RETURN, 0);
                zero = NULL;
                content->son = ret;
            } else if (adding_return_node == 2) {
                ret = node_maker(NULL, NULL, KW_RETURN, 0);
                zero = node_maker(NULL, NULL, NUM_INT, lexval_manager ("0"));
                content->son = ret;
                ret->brother = zero;
            }

            x1->son = content;
        } else {    // 비지 않은 함수
            Node * func_content = x1->son;
            while (func_content->brother != NULL) {
                func_content = func_content->brother;
            }

            Node * content = node_maker(NULL, NULL, NT_CONTENT, 0);
            Node * ret;
            Node * zero;

            if (adding_return_node == 0) {
                ret = NULL;
                zero = NULL;
            } else if (adding_return_node == 1) {
                ret = node_maker(NULL, NULL, KW_RETURN, 0);
                zero = NULL;
                content->son = ret;
            } else if (adding_return_node == 2) {
                ret = node_maker(NULL, NULL, KW_RETURN, 0);
                zero = node_maker(NULL, NULL, NUM_INT, lexval_manager ("0"));
                content->son = ret;
                ret->brother = zero;
            }

            func_content->brother = content;
        }
        
        return x1;
    } else if (nextSymbol.token_number == PN_SEMI) {
        printf("parsing: nt_func_content->pn_semi\n");
        Node * x1 = p_terminal(lex_input, PN_SEMI);
        
        free(x1);

        return NULL;
    } else error(3, nextSymbol);
}

Node * p_nt_block(Lexer_result lex_input){      // <block> ::= "OPEN_BRACE" <instr_list> "CLOSE_BRACE"
    if (nextSymbol.token_number == OPEN_BRACE) {
        printf("parsing: nt_block->open_brace\n");
        Node * x1 = p_terminal(lex_input, OPEN_BRACE);
        Node * x2 = p_nt_instr_list(lex_input);
        Node * x3 = p_terminal(lex_input, CLOSE_BRACE);
        
        free(x1);
        free(x3);
        
        Node * n = node_maker(x2, NULL, NT_BLOCK, 0);

        return n;
    } else error(3, nextSymbol);
}

Node * p_nt_instr_list(Lexer_result lex_input){      // <instr_list> ::= <instr> <instr_list> | ε
    if (first(nextSymbol.token_number, NT_INSTR)) {
        printf("parsing: nt_instr_list->nt_instr\n");
        Node * x1 = p_nt_instr(lex_input);
        Node * x2 = p_nt_instr_list(lex_input);

        x1->brother = x2;

        return x1;
    } else if (follow(nextSymbol.token_number, NT_INSTR_LIST)) {
        printf("parsing: nt_instr_list_null\n");
        Node * n = NULL;

        return n;
    } else error(3, nextSymbol);
}

Node * p_nt_instr(Lexer_result lex_input){      // <instr> ::= <content> | <declr>
    if (first(nextSymbol.token_number, NT_CONTENT)) {
        printf("parsing: nt_instr->nt_content\n");
        Node * x1 = p_nt_content(lex_input);

        return x1;
    } else if (first(nextSymbol.token_number, NT_DECLR)) {
        printf("parsing: nt_instr->nt_declr\n");
        Node * x1 = p_nt_declr(lex_input);

        return x1;
    } else error(3, nextSymbol);
}

Node * p_nt_content(Lexer_result lex_input){    // <content> ::= "KW_RETURN" <exp> "PN_SEMI" | <exp> "PN_SEMI" | "PN_SEMI" | "KW_IF" "OPEN_PAREN" <exp> "CLOSE_PAREN" <content> <else> | "KW_GOTO" IDENT "PN_SEMI" | <label> | <block> | "KW_BREAK" "PN_SEMI" | "KW_CONTINUE" "PN_SEMI" | "KW_WHILE" "OPEN_PAREN" <exp> "CLOSE_PAREN" <content> | "KW_DO" <content> "KW_WHILE" "OPEN_PAREN" <exp> "CLOSE_PAREN" "PN_SEMI" | "KW_FOR" "OPEN_PAREN" <for_init> <for_exp> "PN_SEMI" <for_exp> "CLOSE_PAREN" <content> | "KW_SWITCH" "OPEN_PAREN" <exp> "CLOSE_PAREN" <content> | "KW_CASE" <exp> "OP_COLON" <content> | "KW_DEFAULT" "OP_COLON" <content>
    if (first(nextSymbol.token_number, NT_LABEL) && peek(lex_input, 1).token_number == OP_COLON) {
        printf("parsing: nt_content: nt_label\n");
        Node * x1 = p_nt_label(lex_input);
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);
        
        return n;
    } else if (nextSymbol.token_number == KW_RETURN) {
        printf("parsing: nt_content: KW_RETURN\n");
        Node * x1 = p_terminal(lex_input, KW_RETURN);
        Node * x2 = p_nt_return_exp(lex_input);
        Node * x3 = p_terminal(lex_input, PN_SEMI);

        x1->brother = x2;
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);

        free(x3);

        return n;
    } else if (first(nextSymbol.token_number, NT_EXP)) {
        printf("parsing: nt_content: NT_EXP\n");
        Node * x1 = p_nt_exp(lex_input, 0);
        Node * x2 = p_terminal(lex_input, PN_SEMI);
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);

        free(x2);

        return n;
    } else if (nextSymbol.token_number == PN_SEMI) {
        printf("parsing: nt_content: PN_SEMI\n");
        Node * x1 = p_terminal(lex_input, PN_SEMI);
        
        Node * n = node_maker(NULL, NULL, NT_CONTENT, 0);

        free(x1);

        return n;
    } else if (nextSymbol.token_number == KW_IF) {
        printf("parsing: nt_content: KW_IF\n");
        Node * x1 = p_terminal(lex_input, KW_IF);
        Node * x2 = p_terminal(lex_input, OPEN_PAREN);
        Node * x3 = p_nt_exp(lex_input, 0);
        Node * x4 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x5 = p_nt_content(lex_input);
        Node * x6 = p_nt_else(lex_input);

        x1->son = x3;
        x3->brother = x5;
        x1->brother = x6;
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);
        
        free(x2);
        free(x4);

        return n;
    } else if (nextSymbol.token_number == KW_GOTO) {
        printf("parsing: nt_content: nt_goto\n");
        Node * x1 = p_terminal(lex_input, KW_GOTO);
        Node * x2 = p_terminal(lex_input, IDENT);
        Node * x3 = p_terminal(lex_input, PN_SEMI);
    
        Node * x = node_maker(NULL, NULL, KW_GOTO, x2->token.token_value);
        Node * n = node_maker(x, NULL, NT_CONTENT, 0);

        free(x1);
        free(x2);
        free(x3);

        return n;
    } else if (first(nextSymbol.token_number, NT_BLOCK)) {
        printf("parsing: nt_content: NT_BLOCK\n");
        Node * x1 = p_nt_block(lex_input);
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);
        
        return n;
    } else if (nextSymbol.token_number == KW_BREAK) {
        printf("parsing: nt_content: KW_BREAK\n");
        Node * x1 = p_terminal(lex_input, KW_BREAK);
        Node * x2 = p_terminal(lex_input, PN_SEMI);
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);

        free(x2);

        return n;
    } else if (nextSymbol.token_number == KW_CONTINUE) {
        printf("parsing: nt_content: KW_CONTINUE\n");
        Node * x1 = p_terminal(lex_input, KW_CONTINUE);
        Node * x2 = p_terminal(lex_input, PN_SEMI);
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);

        free(x2);

        return n;
    } else if (nextSymbol.token_number == KW_WHILE) {
        printf("parsing: nt_content: KW_WHILE\n");
        Node * x1 = p_terminal(lex_input, KW_WHILE);
        Node * x2 = p_terminal(lex_input, OPEN_PAREN);
        Node * x3 = p_nt_exp(lex_input, 0);
        Node * x4 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x5 = p_nt_content(lex_input);

        x1->son = x3;
        x3->brother = x5;
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);

        free(x2);
        free(x4);

        return n;
    } else if (nextSymbol.token_number == KW_DO) {
        printf("parsing: nt_content: KW_DO\n");
        Node * x1 = p_terminal(lex_input, KW_DO);
        Node * x2 = p_nt_content(lex_input);
        Node * x3 = p_terminal(lex_input, KW_WHILE);
        Node * x4 = p_terminal(lex_input, OPEN_PAREN);
        Node * x5 = p_nt_exp(lex_input, 0);
        Node * x6 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x7 = p_terminal(lex_input, PN_SEMI);

        x1->son = x2;
        x2->brother = x5;
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);

        free(x3);
        free(x4);
        free(x6);
        free(x7);

        return n;
    } else if (nextSymbol.token_number == KW_FOR) {
        printf("parsing: nt_content: KW_FOR\n");
        Node * x1 = p_terminal(lex_input, KW_FOR);
        Node * x2 = p_terminal(lex_input, OPEN_PAREN);
        Node * x3 = p_nt_for_init(lex_input);
        Node * x4 = p_nt_for_exp(lex_input);
        Node * x5 = p_terminal(lex_input, PN_SEMI);
        Node * x6 = p_nt_for_exp(lex_input);
        Node * x7 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x8 = p_nt_content(lex_input);
        
        Node * for_init_block = node_maker(x3, NULL, NT_BLOCK, 0);

        x1->son = for_init_block;
        x3->brother = x4;
        x4->brother = x6;
        x6->brother = x8;
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);

        free(x2);
        free(x5);
        free(x7);

        return n;
    } else if (nextSymbol.token_number == KW_SWITCH) {
        printf("parsing: nt_content: KW_SWITCH\n");
        Node * x1 = p_terminal(lex_input, KW_SWITCH);
        Node * x2 = p_terminal(lex_input, OPEN_PAREN);
        Node * x3 = p_nt_exp(lex_input, 0);
        Node * x4 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x5 = p_nt_content(lex_input);

        x1->son = x3;
        x3->brother = x5;
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);

        free(x2);
        free(x4);

        return n;
    } else if (nextSymbol.token_number == KW_CASE) {
        printf("parsing: nt_content: KW_CASE\n");
        Node * x1 = p_terminal(lex_input, KW_CASE);
        Node * x2 = p_nt_exp(lex_input, 0);
        Node * x3 = p_terminal(lex_input, OP_COLON);
        Node * x4 = p_nt_content(lex_input);

        x1->son = x2;
        x1->brother = x4;
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);

        free(x3);

        return n;
    } else if (nextSymbol.token_number == KW_DEFAULT) {
        printf("parsing: nt_content: KW_DEFAULT\n");
        Node * x1 = p_terminal(lex_input, KW_DEFAULT);
        Node * x2 = p_terminal(lex_input, OP_COLON);
        Node * x3 = p_nt_content(lex_input);

        x1->brother = x3;
        
        Node * n = node_maker(x1, NULL, NT_CONTENT, 0);
        
        free(x2);

        return n;
    } else error(4, nextSymbol);
}

Node * p_nt_return_exp(Lexer_result lex_input){    // <p_nt_return_exp> ::= <exp> | ε
    if (first(nextSymbol.token_number, NT_EXP)) {
        printf("parsing: nt_return_exp -> nt_exp\n");
        Node * n = p_nt_exp(lex_input, 0);
        
        return n;
    } else if (follow(nextSymbol.token_number, NT_RETURN_EXP)) {
        printf("parsing: nt_return_exp_null\n");

        return NULL;
    } else error(3, nextSymbol);
}

Node * p_nt_else(Lexer_result lex_input){   // <else> ::= "KW_ELSE" <instr> | ε
    if (nextSymbol.token_number == KW_ELSE) {
        printf("parsing: nt_else\n");
        Node * x1 = p_terminal(lex_input, KW_ELSE);
        Node * x2 = p_nt_content(lex_input);

        Node * n = node_maker(x2, NULL, NT_ELSE, 0);

        free(x1);

        return n;
    } else if (follow(nextSymbol.token_number, NT_ELSE)) {
        return NULL;
    } else error(2, nextSymbol);
}

Node * p_nt_label(Lexer_result lex_input){    // <label> ::= IDENT "OP_COLON" <content>
    if (nextSymbol.token_number == IDENT) {
        printf("parsing: nt_label\n");
        Node * x1 = p_terminal(lex_input, IDENT);
        Node * x2 = p_terminal(lex_input, OP_COLON);
        Node * x3 = p_nt_content(lex_input);
        
        Node * n1 = node_maker(NULL, x3, NT_LABEL, x1->token.token_value);

        free(x1);
        free(x2);

        Node * n = node_maker(n1, NULL, NT_CONTENT, 0);

        return n;
    } else error(3, nextSymbol);
}

void specifier_declr_setting (Node * spec, Node * declr) {
    if (declr->token.token_number == IDENT) {
        Node * ident = node_maker(NULL, NULL, IDENT, declr->token.token_value);
        if (spec->brother == NULL) {
            spec->brother = ident;
        } else if (spec->brother->token.token_number == NT_PARAM_LIST) {
            ident->brother = spec->brother;
            spec->brother = ident;
        }
    } else if (declr->token.token_number == OP_MUL) {
        if (spec->son->token.token_number == KW_STATIC && spec->son->brother->token.token_number == KW_EXTERN) spec->son->brother->brother = node_maker(spec->son->brother->brother, NULL, KW_POINTER, 0);
        else spec->son = node_maker(spec->son, NULL, KW_POINTER, 0);
    } else if (declr->token.token_number == NT_PARAM_LIST) {
        if (spec->son->token.token_number == TYPE_FUNC || (spec->son->brother != NULL && spec->son->brother->brother != NULL && spec->son->brother->brother->token.token_number == TYPE_FUNC)) {
            printf("오류: 함수의 반환타입이 함수라고 정의되어 있습니다. 종료합니다.\n");
            exit(1);
        }

        if (spec->son->token.token_number == KW_STATIC && spec->son->brother->token.token_number == KW_EXTERN) spec->son->brother->brother = node_maker(spec->son->brother->brother, NULL, TYPE_FUNC, 0);
        else spec->son = node_maker(spec->son, NULL, TYPE_FUNC, 0);
        

        Node * param_list = node_maker(NULL, NULL, declr->token.token_number, declr->token.token_value);
        param_list->son = copy_tree(declr->son);

        if (spec->brother == NULL) {
            spec->brother = param_list;
        } else if (spec->brother->token.token_number == IDENT) {
            spec->brother->brother = param_list;
        }
    }    

    if (declr->token.token_number != NT_PARAM_LIST && declr->brother != NULL) specifier_declr_setting(spec, declr->brother);
    if (declr->token.token_number != NT_PARAM_LIST && declr->son != NULL) specifier_declr_setting(spec, declr->son);

    if (declr->token.token_number == NT_ARRAY) {
        if (spec->son->token.token_number == TYPE_FUNC || (spec->son->brother != NULL && spec->son->brother->brother != NULL && spec->son->brother->brother->token.token_number == TYPE_FUNC)) {
            printf("오류: 함수의 배열을 정의하고 있습니다. 종료합니다.\n");
            exit(1);
        }
        if (spec->son->token.token_number == KW_STATIC && spec->son->brother->token.token_number == KW_EXTERN) spec->son->brother->brother = node_maker(spec->son->brother->brother, NULL, TYPE_ARRAY, declr->son->token.token_value);
        else spec->son = node_maker(spec->son, NULL, TYPE_ARRAY, declr->son->token.token_value);
    }
}

Node * p_nt_declr(Lexer_result lex_input){   // <declr> ::= <func_declr> | <var_declr> | <struct_declr>
    if (first(nextSymbol.token_number, NT_STRUCT_DECLR) && (first(peek(lex_input, 2).token_number, NT_STRUCT_CONTENT) || follow(peek(lex_input, 2).token_number, NT_STRUCT_CONTENT))) {
        printf("parsing: nt_struct_declr->kw_struct\n");
        Node * x1 = p_terminal(lex_input, KW_STRUCT);
        Node * x2 = p_terminal(lex_input, IDENT);
        Node * x3 = p_nt_struct_content(lex_input);
        Node * x4 = p_terminal(lex_input, PN_SEMI);

        free(x1);
        free(x4);

        x2->brother = x3;
        Node * n = node_maker(x2, NULL, NT_STRUCT_DECLR, 0);

        return n;
    } else if (first(nextSymbol.token_number, NT_SPECIFIER_LIST)) {
        printf("parsing: nt_declr->nt_specifier_list\n");
        Node * x1 = p_nt_specifier_list_calling(lex_input);
        Node * x2 = p_nt_ident_declr(lex_input);
        

        specifier_declr_setting(x1, x2);

        Node * x3;
        Node * n;


        if (x1->brother->brother == NULL) {
            printf("parsing: nt_declr->nt_var_declr\n");
            x3 = p_nt_assign(lex_input);
            Node * x4 = p_terminal(lex_input, PN_SEMI);     
            
            x1->brother->brother = x3;
            free(x4);
            
            n = node_maker(x1, NULL, NT_VAR_DECLR, 0);
        } else if (x1->brother->brother->token.token_number == NT_PARAM_LIST) {
            printf("parsing: nt_declr->nt_func_declr\n");
            int adding_return_node;
            if (x1->son->brother->brother->son->token.token_number == KW_STRUCT) adding_return_node = 0;    // return node 추가 없음
            else if (x1->son->brother->brother->son->token.token_number == KW_VOID) adding_return_node = 1;    // return; 추가
            else adding_return_node = 2;    // return 0; 추가
            x3 = p_nt_func_content(lex_input, adding_return_node);
            
            x1->brother->brother->brother = x3;

            n = node_maker(x1, NULL, NT_FUNC_DECLR, 0);
        } else error(2, nextSymbol);

        
        
        tree_malloc_cleaner(x2);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_var_declr(Lexer_result lex_input){   // <var_declr> ::= <specifier_list> IDENT <assign> "PN_SEMI"
    if (first(nextSymbol.token_number, NT_ASSIGN) || follow(nextSymbol.token_number, NT_ASSIGN)) {
        printf("parsing: nt_var_declr\n");
        Node * x3 = p_nt_assign(lex_input);
        Node * x4 = p_terminal(lex_input, PN_SEMI);        

        free(x4);

        return x3;
    } else error(2, nextSymbol);
}

Node * p_nt_assign(Lexer_result lex_input){   // <assign> ::= "OP_ASSIGN" <exp> | ε
    if (first(nextSymbol.token_number, NT_ASSIGN)) {
        printf("parsing: nt_assign->op_assign\n");
        Node * x1 = p_terminal(lex_input, OP_ASSIGN);
        Node * x2 = p_nt_init(lex_input);

        x1->brother = x2;
        
        Node * n = node_maker(x1, NULL, NT_ASSIGN, 0);

        return n;
    } else if (follow(nextSymbol.token_number, NT_ASSIGN)) {
        printf("parsing: nt_assign_null\n");
        Node * n = node_maker(NULL, NULL, NT_ASSIGN, 0);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_init(Lexer_result lex_input){   //  <init> ::= <exp> | "{" <init> <init_list> <is_comma> "}"
    if (first(nextSymbol.token_number, NT_EXP)) {
        printf("parsing: nt_init->nt_exp\n");
        Node * n = p_nt_exp(lex_input, 0);

        return n;
    } else if (nextSymbol.token_number == OPEN_BRACE) {
        printf("parsing: nt_init->open_brace\n");
        Node * x1 = p_terminal(lex_input, OPEN_BRACE);
        Node * x2 = p_nt_init(lex_input);
        Node * x3 = p_nt_init_list(lex_input);
        Node * x4 = p_nt_is_comma(lex_input);   // return NULL
        Node * x5 = p_terminal(lex_input, CLOSE_BRACE);

        x2->brother = x3;

        free(x1);
        free(x5);

        Node * n = node_maker(x2, NULL, NT_INIT, 0);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_init_list(Lexer_result lex_input){   //  <init> ::= <exp> | "{" <init> <init_list> <is_comma> "}"
    if (nextSymbol.token_number == PN_COMMA && first(peek(lex_input, 1).token_number, NT_INIT)) {
        printf("parsing: nt_init_list->pn_comma\n");
        Node * x1 = p_terminal(lex_input, PN_COMMA);
        Node * x2 = p_nt_init(lex_input);
        Node * x3 = p_nt_init_list(lex_input);
        
        x2->brother = x3;

        free(x1);

        return x2;
    } else if (follow(nextSymbol.token_number, NT_INIT_LIST)) {
        printf("parsing: nt_init_list_null\n");

        return NULL;
    } else error(2, nextSymbol);
}

Node * p_nt_is_comma(Lexer_result lex_input) {
    if (nextSymbol.token_number == PN_COMMA) {
        printf("parsing: nt_is_comma->pn_comma\n");
        Node * x1 = p_terminal(lex_input, PN_COMMA);

        free(x1);

        return NULL;
    } else if (follow(nextSymbol.token_number, NT_IS_COMMA)) {
        printf("parsing: nt_is_comma_null\n");

        return NULL;
    } else error(2, nextSymbol);
}

Node * p_nt_struct_declr(Lexer_result lex_input) {
    if (first(nextSymbol.token_number, NT_STRUCT_DECLR)) {
        /*printf("parsing: nt_struct_declr->kw_struct\n");
        Node * x1 = p_terminal(lex_input, KW_STRUCT);
        Node * x2 = p_terminal(lex_input, IDENT);
        Node * x3 = p_nt_struct_content(lex_input);
        Node * x4 = p_terminal(lex_input, PN_SEMI);

        free(x1);
        free(x4);

        x2->brother = x3;
        Node * n = node_maker(x2, NULL, NT_STRUCT_DECLR, 0);

        return n;*/
    } else error(2, nextSymbol);
}

Node * p_nt_struct_content(Lexer_result lex_input) {
    if (first(nextSymbol.token_number, NT_STRUCT_CONTENT)) {
        printf("parsing: nt_struct_content->open_brace\n");
        Node * x1 = p_terminal(lex_input, OPEN_BRACE);
        Node * x2 = p_nt_member_declr(lex_input);
        Node * x3 = p_nt_member_list(lex_input);
        Node * x4 = p_terminal(lex_input, CLOSE_BRACE);

        free(x1);
        free(x4);

        x2->brother = x3;

        Node * n = node_maker(x2, NULL, NT_STRUCT_CONTENT, 0);
        
        return n;
    } else if (follow(nextSymbol.token_number, NT_STRUCT_CONTENT)) {
        printf("parsing: nt_struct_content: null\n");

        return NULL;
    } else error(2, nextSymbol);
}

Node * p_nt_member_declr(Lexer_result lex_input) {
    if (first(nextSymbol.token_number, NT_MEMBER_DECLR)) {
        printf("parsing: nt_member_declr->nt_type_list\n");
        Node * x1 = p_nt_type_list_calling(lex_input);
        Node * x2 = p_nt_ident_declr(lex_input);
        Node * x3 = p_terminal(lex_input, PN_SEMI);

        specifier_declr_setting(x1, x2);

        free(x3);
        tree_malloc_cleaner(x2);

        Node * n = node_maker(x1, NULL, NT_MEMBER_DECLR, 0);
        
        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_member_list(Lexer_result lex_input) {
    if (first(nextSymbol.token_number, NT_MEMBER_DECLR)) {
        printf("parsing: nt_member_list->nt_member_declr\n");
        Node * x1 = p_nt_member_declr(lex_input);
        Node * x2 = p_nt_member_list(lex_input);

        x1->brother = x2;
        
        return x1;
    } else if (follow(nextSymbol.token_number, NT_MEMBER_LIST)) {
        printf("parsing: nt_member_list: null\n");

        return NULL;
    } else error(2, nextSymbol);
}

Node * p_nt_for_init(Lexer_result lex_input){   // <for_init> ::= <declr> | <exp> ";" | ";"
    if (first(nextSymbol.token_number, NT_VAR_DECLR)) {
        printf("parsing: nt_for_init: var_declr\n");
        Node * x1 = p_nt_declr(lex_input);

        Node * n = node_maker(x1, NULL, NT_FOR_INIT, 0);

        if (x1->token.token_number != NT_VAR_DECLR) {
            printf("ERROR: for 루프의 초기 선언으로 함수가 선언되었습니다. 종료합니다.\n");
            exit(1);
        }

        if (x1->son->son->token.token_value == 1) {
            printf("ERROR: for 루프의 초기 선언에 static 키워드가 있습니다. 종료합니다.\n");
            exit(1);
        } else if (x1->son->son->brother->token.token_value == 1) {
            printf("ERROR: for 루프의 초기 선언에 extern 키워드가 있습니다. 종료합니다.\n");
            exit(1);
        }
        
        return n;
    } else if (first(nextSymbol.token_number, NT_EXP)) {
        printf("parsing: nt_for_init: exp\n");
        Node * x1 = p_nt_exp(lex_input, 0);
        Node * x2 = p_terminal(lex_input, PN_SEMI);

        x1->brother = x2;

        Node * n = node_maker(x1, NULL, NT_FOR_INIT, 0);
        
        return n;
    } else if (nextSymbol.token_number == PN_SEMI) {
        printf("parsing: nt_for_init: semicolon\n");
        Node * x1 = p_terminal(lex_input, PN_SEMI);

        Node * n = node_maker(x1, NULL, NT_FOR_INIT, 0);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_for_exp(Lexer_result lex_input){   // <for_exp> ::= <exp> | ε
    if (first(nextSymbol.token_number, NT_EXP)) {
        printf("parsing: nt_for_exp: exp\n");
        Node * x1 = p_nt_exp(lex_input, 0);
        
        return x1;
    } else if (follow(nextSymbol.token_number, NT_EXP)) {
        printf("parsing: nt_for_exp: null\n");
        Node * n = node_maker(NULL, NULL, NT_FOR_EXP, 0);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_exp(Lexer_result lex_input, int min_priority){        // <exp> ::= <factor> | <exp> <binary_op> <exp> | <exp> "OP_QUESTION" <exp> " OP_COLON" <exp>
    if (first(nextSymbol.token_number, NT_EXP)) {
        printf("parsing: nt_exp\n");
        Node * left = p_nt_cast_unary_exp(lex_input);
        
        while (((first(nextSymbol.token_number, NT_BINARY_OP)) || nextSymbol.token_number == OP_QUESTION) && (priority_table[nextSymbol.token_number] >= min_priority)) {
            if (nextSymbol.token_number >= OP_ASSIGN && nextSymbol.token_number <= OP_ASREQ) {
                int op_priority = priority_table[nextSymbol.token_number];
                Node * operator = p_nt_binary_op(lex_input);
                Node * right = p_nt_exp(lex_input, op_priority);

                operator->brother = left;
                left->brother = right;

                Node * new_left = node_maker(operator, NULL, NT_EXP, 0);
                left = new_left;
            } else if (nextSymbol.token_number == OP_QUESTION) {
                int op_priority = priority_table[nextSymbol.token_number];
                Node * op_question = p_nt_binary_op(lex_input);
                Node * middle = p_nt_exp(lex_input, 0);
                Node * op_colon = p_nt_binary_op(lex_input);
                Node * right = p_nt_exp(lex_input, op_priority);

                op_question->brother = left;
                left->brother = middle;
                middle->brother = right;

                free(op_colon);

                Node * new_left = node_maker(op_question, NULL, NT_EXP, 0);
                left = new_left;
            } else {
                int op_priority = priority_table[nextSymbol.token_number];
                Node * operator = p_nt_binary_op(lex_input);
                Node * right = p_nt_exp(lex_input, (op_priority + 1));

                operator->brother = left;
                left->brother = right;

                Node * new_left = node_maker(operator, NULL, NT_EXP, 0);
                left = new_left;
            }
        }
        
        return left;
    } else error(1, nextSymbol);
}

Node * p_nt_cast_unary_exp(Lexer_result lex_input){   // <cast_unary_exp> ::= <unary_exp> | "(" <type_list> <cast_declr> ")" <cast_unary_exp>
    if (nextSymbol.token_number == OPEN_PAREN && first(peek(lex_input, 1).token_number, NT_TYPE)) {
        printf("parsing: nt_cast_unary_exp\n");
        Node * x1 = p_terminal(lex_input, OPEN_PAREN);
        Node * type = p_nt_type_list_calling(lex_input);
        Node * declr = p_nt_cast_declr(lex_input);
        if (declr != NULL) {
            specifier_declr_setting(type, declr);
        tree_malloc_cleaner(declr);
        }        
        Node * x3 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x4 = p_nt_cast_unary_exp(lex_input);

        Node * x2 = node_maker(type->son, NULL, NT_CAST, 0);

        x2->brother = x4;

        free(x1);
        free(x3);
        free(type);
        
        Node * n = node_maker(x2, NULL, NT_EXP, 0);

        return n;
    } else if (first(nextSymbol.token_number, NT_UNARY_EXP)) {
        printf("parsing: nt_for_exp: null\n");
        Node * n = p_nt_unary_exp(lex_input);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_unary_exp(Lexer_result lex_input) {
    if (first(nextSymbol.token_number, NT_UNARY_OP)) {
        printf("parsing: nt_unary_exp\n");
        Node * x1 = p_nt_unary_op(lex_input);
        Node * x2 = p_nt_cast_unary_exp(lex_input);

        x1->brother = x2;

        Node * n = node_maker(x1, NULL, NT_EXP, 0);

        return n;
    } else if (nextSymbol.token_number == OP_MUL) {
        printf("parsing: nt_unary_exp\n");
        Node * x1 = node_maker(NULL, NULL, OP_DEREFER, 0);
        get_nextSymbol(lex_input);
        Node * x2 = p_nt_cast_unary_exp(lex_input);

        x1->brother = x2;

        Node * n = node_maker(x1, NULL, NT_EXP, 0);

        return n;
    } else if (nextSymbol.token_number == OP_AND) {
        printf("parsing: nt_unary_exp\n");
        Node * x1 = node_maker(NULL, NULL, OP_ADDROF, 0);
        get_nextSymbol(lex_input);
        Node * x2 = p_nt_cast_unary_exp(lex_input);

        x1->brother = x2;

        Node * n = node_maker(x1, NULL, NT_EXP, 0);

        return n;
    } else if (first(nextSymbol.token_number, NT_FACTOR)) {
        printf("parsing: nt_unary_exp\n");
        Node * x1 = p_nt_factor(lex_input);
        
        return x1;
        
    } else if (first(nextSymbol.token_number, NT_SIZEOF_EXP)) {
        printf("parsing: nt_unary_exp\n");
        Node * x1 = p_terminal(lex_input, KW_SIZEOF);
        Node * x2 = p_nt_sizeof_exp(lex_input);
        
        x1->brother = x2;

        Node * n = node_maker(x1, NULL, NT_EXP, 0);
        
        return n;
        

        
    } else error(2, nextSymbol);
}

Node * p_nt_array_exp(Lexer_result lex_input) {
    if (nextSymbol.token_number == OPEN_BRACK) {
        Node * x1 = p_terminal(lex_input, OPEN_BRACK);
        Node * x2 = p_nt_exp(lex_input, 0);
        Node * x3 = p_terminal(lex_input, CLOSE_BRACK);
        Node * x4 = p_nt_postfix(lex_input);

        free(x1);
        free(x3);

        Node * n = node_maker(x2, x4, NT_ARRAY_EXP, 0);

        return n;
    } else if (follow(nextSymbol.token_number, NT_ARRAY_EXP)) {
        return NULL;
    } else error(2, nextSymbol);
}

Node * p_nt_sizeof_exp(Lexer_result lex_input) {
    if (nextSymbol.token_number == OPEN_PAREN && first(peek(lex_input, 1).token_number, NT_TYPE)) {
        printf("parsing: nt_cast_unary_exp\n");
        Node * x1 = p_terminal(lex_input, OPEN_PAREN);
        Node * type = p_nt_type_list_calling(lex_input);
        Node * declr = p_nt_cast_declr(lex_input);
        if (declr != NULL) {
            specifier_declr_setting(type, declr);
        tree_malloc_cleaner(declr);
        }        
        Node * x3 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x2 = node_maker(type->son, NULL, NT_CAST, 0);


        free(x1);
        free(x3);
        free(type);
        
        Node * n = node_maker(x2, NULL, NT_SIZEOF_EXP, 0);

        return n;
    } else if (first(nextSymbol.token_number, NT_UNARY_EXP)) {
        printf("parsing: nt_for_exp: null\n");
        Node * n = p_nt_unary_exp(lex_input);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_factor(Lexer_result lex_input){        // <factor> ::= <num> | IDENT <postfix> | <unary_op> <factor> | "OPEN_PAREN" <exp> "CLOSE_PAREN" | STR_CHAR <string_list>
    if (first(nextSymbol.token_number, NT_NUM)) {
        printf("parsing: nt_factor\n");
        Node * x1 = p_nt_num(lex_input);     

        Node * x2 = p_nt_array_exp(lex_input);
        x1->brother = x2;

        if (x1->brother != NULL) {
            Node * n = node_maker(x1, NULL, NT_EXP, 0);
            return n;
        } else return x1;
    } else if (nextSymbol.token_number == IDENT) {
        printf("parsing: nt_factor\n");
        Node * x1 = p_terminal(lex_input, IDENT);
        Node * x2 = p_nt_postfix(lex_input);

        x1->brother = x2;

        Node * n = node_maker(x1, NULL, NT_EXP, 0);

        return n;
    } else if (nextSymbol.token_number == OPEN_PAREN && first(peek(lex_input, 1).token_number, NT_EXP)) {
        printf("parsing: nt_factor\n");
        Node * x1 = p_terminal(lex_input, OPEN_PAREN);
        Node * x2 = p_nt_exp(lex_input, 0);
        Node * x3 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x4 = p_nt_postfix(lex_input);

        free(x1);
        free(x3);

        if (x4 != NULL) {
            x2->brother = x4;

            Node * n = node_maker(x2, NULL, NT_EXP, 0);

            return n;
        } else return x2;

    } else if (nextSymbol.token_number == STR_CHAR) {
        printf("parsing: nt_factor\n");
        // 이스케이프 해제
        char * escape_removed_string = string_escape_remover(lexval_finder(nextSymbol.token_value));

        nextSymbol.token_value = lexval_manager(escape_removed_string);
        free(escape_removed_string);

        
        // 파싱
        Node * x1 = p_terminal(lex_input, STR_CHAR);
        Node * x2 = p_nt_string_list(lex_input);     
        
        x1->brother = x2;
        

        // 문자열 합치기
        int str_size = 1;   // \0 자리를 위해 1로 시작
        Node * cur_str = x1;
        for(int i = 0; cur_str != NULL; i++) {
            str_size += strlen(lexval_finder(cur_str->token.token_value));
            cur_str = cur_str->brother;
        }

        char * merged_str = malloc(sizeof(char) * str_size);
        merged_str[0] = '\0';
        cur_str = x1;
        for(int i = 0; cur_str != NULL; i++) {
            strcat(merged_str, lexval_finder(cur_str->token.token_value));
            cur_str = cur_str->brother;
        }

        x1->token.token_value = lexval_manager(merged_str);
        if (x1->brother != NULL) tree_malloc_cleaner(x1->brother);
        x1->brother = NULL;
        free(merged_str);

        Node * x3 = p_nt_array_exp(lex_input);
        x1->brother = x3;

        Node * n = node_maker(x1, NULL, NT_EXP, 0);

        return n;
    } else error(1, nextSymbol);
}

Node * p_nt_string_list(Lexer_result lex_input) {
    if (first(nextSymbol.token_number, NT_STRING_LIST)) {
        printf("parsing: nt_string_list->str_char\n");
        char * escape_removed_string = string_escape_remover(lexval_finder(nextSymbol.token_value));
        
        nextSymbol.token_value = lexval_manager(escape_removed_string);
        free(escape_removed_string);
        
        Node * x1 = p_terminal(lex_input, STR_CHAR);
        Node * x2 = p_nt_string_list(lex_input);     

        x1->brother = x2;

        return x1;
    } else if (follow(nextSymbol.token_number, NT_STRING_LIST)) {
        printf("parsing: nt_string_list_null\n");

        return NULL;
    } else error(2, nextSymbol);
}

char * string_escape_remover(char * escape_string) {
    int str_size = strlen(escape_string) + 1;
    int new_str_count = 0;
    char * escape_removed_string = malloc(sizeof(char) * str_size);
    for(int i = 0; i < str_size; i++) {
        if (escape_string[i] != '\\') escape_removed_string[new_str_count] = escape_string[i];
        else {
            switch (escape_string[i + 1]) {
                case '\'': {
                    escape_removed_string[new_str_count] = 39;
                    break;
                }                
                case '\"': {
                    escape_removed_string[new_str_count] = 34;
                    break;
                }                
                case '\?': {
                    escape_removed_string[new_str_count] = 63;
                    break;
                }                
                case '\\': {
                    escape_removed_string[new_str_count] = 92;
                    break;
                }                
                case 'a': {
                    escape_removed_string[new_str_count] = 7;
                    break;
                }                
                case 'b': {
                    escape_removed_string[new_str_count] = 8;
                    break;
                }                
                case 'f': {
                    escape_removed_string[new_str_count] = 12;
                    break;
                }                
                case 'n': {
                    escape_removed_string[new_str_count] = 10;
                    break;
                }                
                case 'r': {
                    escape_removed_string[new_str_count] = 13;
                    break;
                }                
                case 't': {
                    escape_removed_string[new_str_count] = 9;
                    break;
                }                
                case 'v': {
                    escape_removed_string[new_str_count] = 11;
                    break;
                }                
            }
            i++;
        }

        new_str_count++;
    }

    return escape_removed_string;
}

Node * p_nt_cast_declr(Lexer_result lex_input) {
    if (nextSymbol.token_number == OP_MUL) {
        Node * x1 = p_terminal(lex_input, OP_MUL);
        Node * x2 = p_nt_cast_declr(lex_input);

        x1->brother = x2;

        Node * n = node_maker(x1, NULL, NT_CAST_DECLR, 0);

        return n;
    } else if (nextSymbol.token_number == OPEN_PAREN) {
        printf("parsing: nt_postfix->open_paren\n");
        Node * x1 = p_terminal(lex_input, OPEN_PAREN);
        Node * x2 = p_nt_cast_declr(lex_input);
        Node * x3 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x4 = p_nt_array(lex_input);

        if (x2 == NULL) return NULL;
        else x2->brother = x4;

        free(x1);
        free(x3);

        Node * n = node_maker(x2, NULL, NT_CAST_DECLR, 0);

        return n;
    } else if (first(nextSymbol.token_number, NT_ARRAY) || follow(nextSymbol.token_number, NT_ARRAY) ) {
        printf("parsing: nt_cast_declr_null\n");
        Node * n = p_nt_array(lex_input);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_postfix(Lexer_result lex_input){   // <postfix> ::= "OP_INCREMENT" | "OP_DECREMENT" | "OPEN_PAREN" <arg_list> "CLOSE_PAREN" | ε
    if (nextSymbol.token_number == OP_INCREMENT || nextSymbol.token_number == OP_DECREMENT) {
        Node * x1 = p_t_OP_INCRE_DECRE(lex_input, 1);    // 0: pre, 1: post
        Node * x2 = p_nt_postfix(lex_input);

        x1->brother = x2;
        
        return x1;    
    } else if (nextSymbol.token_number == OPEN_PAREN) {
        printf("parsing: nt_postfix->open_paren\n");
        Node * x1 = p_terminal(lex_input, OPEN_PAREN);
        Node * x2 = p_nt_arg_list(lex_input);
        Node * x3 = p_terminal(lex_input, CLOSE_PAREN);
        Node * x4 = p_nt_postfix(lex_input);

        x2->brother = x4;

        free(x1);
        free(x3);
        
        return x2;
    } else if (first(nextSymbol.token_number, NT_ARRAY_EXP)) {
        printf("parsing: nt_postfix->nt_array_exp\n");
        Node * x1 = p_nt_array_exp(lex_input);    // 0: pre, 1: post

        return x1;
    } else if (first(nextSymbol.token_number, NT_DOT)) {
        printf("parsing: nt_postfix->nt_dot\n");
        Node * x1 = p_nt_dot(lex_input);

        return x1;
    } else if (first(nextSymbol.token_number, NT_ARROW)) {
        printf("parsing: nt_postfix->nt_arrow\n");
        Node * x1 = p_nt_arrow(lex_input);

        return x1;
    } else if (follow(nextSymbol.token_number, NT_POSTFIX)) {
        printf("parsing: nt_postfix_null\n");

        return NULL;
    } else error(2, nextSymbol);
}

Node * p_nt_arg_list(Lexer_result lex_input){   // <arg_list> ::= <exp> <arg> | ε
    if (first(nextSymbol.token_number, NT_EXP)) {
        printf("parsing: nt_arg_list->nt_exp\n");
        Node * x1 = p_nt_exp(lex_input, 0);
        Node * x2 = p_nt_arg(lex_input);

        x1->brother = x2;
        
        Node * n = node_maker(x1, NULL, NT_ARG_LIST, 0);

        return n;
    } else if (follow(nextSymbol.token_number, NT_ARG_LIST)) {
        printf("parsing: nt_arg_list_null\n");
        Node * n = node_maker(NULL, NULL, NT_ARG_LIST, 0);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_arg(Lexer_result lex_input){   // <arg> ::= "PN_COMMA" <exp> <arg> | ε
    if (nextSymbol.token_number == PN_COMMA) {
        printf("parsing: nt_arg_list->pn_comma\n");
        Node * x1 = p_terminal(lex_input, PN_COMMA);
        Node * x2 = p_nt_exp(lex_input, 0);
        Node * x3 = p_nt_arg(lex_input);

        x2->brother = x3;
        
        free(x1);

        return x2;
    } else if (follow(nextSymbol.token_number, NT_ARG)) {
        printf("parsing: nt_arg_list_null\n");
        Node * n = NULL;

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_dot(Lexer_result lex_input) {
    if (nextSymbol.token_number == OP_DOT) {
        Node * x1 = p_terminal(lex_input, OP_DOT);
        Node * x2 = p_terminal(lex_input, IDENT);
        Node * x3 = p_nt_postfix(lex_input);

        free(x1);

        Node * n = node_maker(x2, x3, NT_DOT, 0);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_arrow(Lexer_result lex_input) {
    if (nextSymbol.token_number == OP_ARROW) {
        Node * x1 = p_terminal(lex_input, OP_ARROW);
        Node * x2 = p_terminal(lex_input, IDENT);
        Node * x3 = p_nt_postfix(lex_input);

        free(x1);

        Node * n = node_maker(x2, x3, NT_ARROW, 0);

        return n;
    } else error(2, nextSymbol);
}

Node * p_nt_num(Lexer_result lex_input) {
    if (nextSymbol.token_number == NUM_INT) {
        printf("parsing: nt_factor\n");
        errno = 0;
        long val = strtol(lexval_finder(nextSymbol.token_value), NULL, 10);
        if (errno == ERANGE || val > 2147483647L) {
            printf("범위를 초과하는 정수값이 들어왔습니다. 종료합니다.\n");
            exit(1);
        }
        Node * x1 = p_terminal(lex_input, NUM_INT);

        return x1;
    } else if (nextSymbol.token_number == NUM_LONG) {
        printf("parsing: nt_factor\n");
        errno = 0;
        long val = strtol(lexval_finder(nextSymbol.token_value), NULL, 10);
        if (errno == ERANGE || val > 2147483647L) {
            printf("범위를 초과하는 정수값이 들어왔습니다. 종료합니다.\n");
            exit(1);
        }
        Node * x1 = p_terminal(lex_input, NUM_LONG);

        return x1;
    } else if (nextSymbol.token_number == NUM_UINT) {
        printf("parsing: nt_factor\n");
        errno = 0;
        long val = strtol(lexval_finder(nextSymbol.token_value), NULL, 10);
        if (errno == ERANGE || val > 4294967295L) {
            printf("범위를 초과하는 정수값이 들어왔습니다. 종료합니다.\n");
            exit(1);
        }
        Node * x1 = p_terminal(lex_input, NUM_UINT);

        return x1;
    } else if (nextSymbol.token_number == NUM_ULONG) {
        printf("parsing: nt_factor\n");
        errno = 0;
        long val = strtol(lexval_finder(nextSymbol.token_value), NULL, 10);
        if (errno == ERANGE || val > 4294967295L) {
            printf("범위를 초과하는 정수값이 들어왔습니다. 종료합니다.\n");
            exit(1);
        }
        Node * x1 = p_terminal(lex_input, NUM_ULONG);

        return x1;
    } else if (nextSymbol.token_number == NUM_CHAR) {
        printf("parsing: nt_factor\n");
        unsigned char * val = lexval_finder(nextSymbol.token_value);
        int ascii_val;

        ascii_val = char_to_ascii(val);

        char str[4];
        snprintf(str, sizeof(str), "%d", ascii_val);
        
        nextSymbol.token_number = NUM_INT;
        nextSymbol.token_value = lexval_manager(str);
        Node * x1 = p_terminal(lex_input, NUM_INT);

        return x1;
    } else error(2, nextSymbol);
}

Node * p_nt_unary_op(Lexer_result lex_input){      // <unary_op> ::= "OP_TILDE" | "OP_NEG"
    printf("parsing: nt_unary_op\n");
    Node * x1;

    switch (nextSymbol.token_number) {
        case OP_TILDE: case OP_LOGIC_NOT: 
            x1 = p_terminal(lex_input, nextSymbol.token_number);
            return x1;

        case OP_MINUS:
            x1 = p_t_OP_MINUS(lex_input, OP_NEG);
            return x1;

        case OP_INCREMENT:
        case OP_DECREMENT:
            x1 = p_t_OP_INCRE_DECRE(lex_input, 0);    // 0: pre
            return x1;

        default: error(3, nextSymbol);
    }
}

Node * p_nt_binary_op(Lexer_result lex_input){      // <binary_op> ::= "OP_ADD" | "OP_SUB" | "OP_MUL" | "OP_DIV" | "OP_MOD"
    printf("parsing: nt_binary_op\n");
    Node * x1;

    switch (nextSymbol.token_number) {
        case OP_ADD: case OP_MUL: case OP_DIV: case OP_MOD: case OP_AND: case OP_OR: case OP_XOR: case OP_SHL: case OP_ASR: case OP_LOGIC_AND: case OP_LOGIC_OR: case OP_EQ: case OP_NE: case OP_LT: case OP_GT: case OP_LE: case OP_GE: case OP_ASSIGN: case OP_ADDEQ: case OP_SUBEQ: case OP_MULEQ: case OP_DIVEQ: case OP_MODEQ: case OP_ANDEQ: case OP_OREQ: case OP_XOREQ: case OP_SHLEQ: case OP_ASREQ: case OP_QUESTION: case OP_COLON:
            x1 = p_terminal(lex_input, nextSymbol.token_number);
            return x1;
        
        case OP_MINUS:
            x1 = p_t_OP_MINUS(lex_input, OP_SUB);
            return x1;
            
        default: error(3, nextSymbol);
    }
}




/* **************************************
*****************************************
*****************************************
***********                   ***********
***********    MAIN PARSER    ***********
***********                   ***********
*****************************************
*****************************************
************************************** */

Node * parser(Lexer_result lex_input, char *parse_name)
{
    symbolCount = 0;
    Node * ast_top = node_maker(NULL, NULL, NT_PROGRAM, 0);
;


    FILE *parsefp = fopen(parse_name, "w");         // 처리 결과 ast를 저장할 파일 오픈

    if (parsefp == NULL) {           // 두 파일 중 하나라도 열지 못할 시 비정상 종료
        printf("Parse 결과를 저장할 파일 읽기 실패. 시도한 파일명: %s\n", parse_name);
        exit(1);
    }


    get_nextSymbol(lex_input);
    ast_top->son = p_nt_program(lex_input);

    if (nextSymbol.token_number != 999) {
        printf("Parse Error: parsing이 마무리되지 않은 lexeme가 남은 채 parsing이 종료되었습니다. 현재 처리되어야 할 토큰: <%d, %d>\n", nextSymbol.token_number, nextSymbol.token_value);
        exit(0);
    }


    bin_tree_file_printer(ast_top, parsefp);


    printf("Parsing Finished.\n");
    fclose(parsefp);

    bin_tree_printer(ast_top);

    return ast_top;
}