/* ****************************************************
*******************************************************
*******************************************************
***********                                 ***********
***********    TAG: Three-Addr GISA Code    ***********
***********                                 ***********
*******************************************************
*******************************************************
*******************************************************

    AST
    [[NUM_INT]]

    TAG
    NUM_INT


    AST
    [[<unary_op> (exp)]]

    TAG
    t1 = [[exp]]
    t = <unary_op> t1


    AST
    [[<binary_op> (exp)]]

    TAG
    t1 = [[exp]]
    t2 = [[exp]]
    t = <unary_op> t1 t2


    AST
    [[KW_RETURN (exp)]]

    TAG
    t1 = [[exp]]
    KW_RETURN t1

*/

#include "gisa_compiler.h"


int temp_count;     // 0은 처음 입력값이므로 1부터 변수 배정. symbol count 이후부터 임시변수 시작.
int label_count;    // goto label의 개수 이후 번호부터 임시라벨 생성.


Symbol_table * temp_table;


Node * tag_terminal(Node * ast);
Node * tag_nt_program(Node * ast);
Node * tag_nt_function(Node * ast);
Node * tag_nt_param_list(Node * ast);
Node * tag_nt_block(Node * ast, int temp_in_rA, int temp_in_rB);
Node * tag_nt_instr(Node * ast, int temp_in_rA, int temp_in_rB);
Node * tag_nt_instr_interpret_load(Node * ast, int temp_in_rA, int temp_in_rB);
Node * tag_nt_instr_interpreting(Node * ast, int temp_in_rA, int temp_in_rB);
Node * tag_nt_init (Node * node, int dst, int offset, int temp_in_rA, int temp_in_rB);
Node * line_op_logic_not(Node * ast, int temp_in_rA, int temp_in_rB);
Node * line_op_logic_and_or(Node * ast, int temp_in_rA, int temp_in_rB);
Node * line_op_comp(Node * ast, int temp_in_rA, int temp_in_rB);
Node * line_if(Node * ast, int temp_in_rA, int temp_in_rB);
Node * line_op_question(Node * ast, int temp_in_rA, int temp_in_rB);
Node * line_while(Node * ast, int temp_in_rA, int temp_in_rB);
Node * line_do(Node * ast, int temp_in_rA, int temp_in_rB);
Node * line_for(Node * ast, int temp_in_rA, int temp_in_rB);
Node * line_switch(Node * ast, int temp_in_rA, int temp_in_rB);


int temp_registration(Node * type_tree);
Node * type_regulation(Node * node);
int type_size(Node * node, int size);
Node * tag_nt_cast(Node * ast, int temp_in_rA, int temp_in_rB);



int temp_registration(Node * type_tree){
    Symbol_info * symbol = malloc(sizeof(Symbol_info));
    symbol->name = TAG_TEMP;
    symbol->id = temp_count;
    // symbol_id_count++;
    symbol->type_tree = copy_tree(type_tree);
    type_regulation(symbol->type_tree);
    symbol->size = type_size(symbol->type_tree, 0);
    symbol->location.type = 0;
    symbol->location.location = 0;
    symbol->is_func = 0;
    symbol->having_body = 0;
    symbol->is_global = 0;
    symbol->is_linkage = 0;
    symbol->init_option = 0;
    symbol->init_value = 0;
    symbol->init_val_list = NULL;

    temp_table->symbols[temp_table->count++] = symbol;

    if (temp_table->count == temp_table->limit) {
        temp_table->limit *= 2;
        temp_table->symbols = realloc(temp_table->symbols, sizeof(Symbol_info*) * temp_table->limit);
    }

    printf("바이트 폭이 %d인 ID %d 임시변수를 저장했습니다.\n", symbol->size, symbol->id);

        

    return temp_count++;
}


Node * type_regulation(Node * node) {
    if ((node->token.token_number == KW_INT || node->token.token_number == KW_LONG) && node->brother == NULL) {
        node->token.token_number = TYPE_BYTEWIDTH;
        node->token.token_value = 4;
    } else if ((node->token.token_number == KW_SHORT) && node->brother == NULL) {
        node->token.token_number = TYPE_BYTEWIDTH;
        node->token.token_value = 2;
    } else if ((node->token.token_number == KW_CHAR) && node->brother == NULL) {
        node->token.token_number = TYPE_BYTEWIDTH;
        node->token.token_value = 1;
    } else if ((node->token.token_number == KW_POINTER) && node->brother == NULL) {
        node->token.token_value = 4;
    } else if (node->token.token_number == KW_NOSIGN) {
        node->token.token_number = KW_SIGNED;
    } else if (node->token.token_number == KW_VOID) {
        node->token.token_number = TYPE_VOID;
        node->token.token_value = 0;
    } else if (((node->token.token_number == TYPE_BYTEWIDTH || node->token.token_number == TYPE_FUNC || node->token.token_number == TYPE_VOID) && node->brother == NULL) || ((node->token.token_number == KW_UNSIGNED || node->token.token_number == KW_SIGNED) && node->brother != NULL) || node->token.token_number == TYPE_ARRAY || node->token.token_number == KW_STRUCT) {
        
    } else {
        printf("오류: 잘못 정의된 타입트리입니다.\n");
        bin_tree_printer(node);
        exit(1);
    }

    /*int bytewidth = type_tree_size(node);
    if (node->son != NULL) tree_malloc_cleaner(node->son);
    if (node->brother != NULL) tree_malloc_cleaner(node->brother);
    node->token.token_number = TYPE_BYTEWIDTH;
    node->token.token_value = bytewidth;*/

    if (node->token.token_number == TYPE_ARRAY) {
        int bytewidth = type_tree_size(node);
        if (node->son != NULL) {
            tree_malloc_cleaner(node->son);
            node->son = NULL;
        }
        if (node->brother != NULL) {
            tree_malloc_cleaner(node->brother);
            node->brother = NULL;
        }
        node->token.token_number = TYPE_BYTEWIDTH;
        node->token.token_value = bytewidth;
    } else {
        if (node->son != NULL) type_regulation(node->son);
        if (node->brother != NULL) type_regulation(node->brother);
    }
    

    return node;
}

int type_size(Node * node, int size) {
    if (node->token.token_number == KW_STRUCT) size += struct_finder_from_struct_id(node->token.token_value)->size;
    else size += node->token.token_value;

    if (node->token.token_number == KW_POINTER) return size;
    if (node->son != NULL) size = type_size(node->son, size);
    if (node->brother != NULL) size = type_size(node->brother, size);
    return size;
}

Node * tag_nt_cast(Node * ast, int temp_in_rA, int temp_in_rB) {
    type_regulation(ast->son->son);
    type_regulation(ast->son->brother->son->son);

    Node * casting_type = ast->son->son;
    Node * original_type = ast->son->brother->son->son;
    Node * casting_instr;

    int casting_type_size = (casting_type->token.token_number == KW_POINTER) ? 4 : (casting_type->token.token_number == TYPE_VOID) ? 0 : (casting_type->token.token_number == KW_STRUCT) ? struct_finder_from_struct_id(casting_type->token.token_value)->size : casting_type->brother->token.token_value;
    int original_type_size = (original_type->token.token_number == KW_POINTER) ? 4 : (original_type->token.token_number == TYPE_VOID) ? 0 : (original_type->token.token_number == KW_STRUCT) ? struct_finder_from_struct_id(original_type->token.token_value)->size : original_type->brother->token.token_value;


    if (compare_tree(casting_type, original_type) == 1) {
        printf("같은 비트폭으로 캐스팅을 시도하고 있습니다. 캐스팅을 생략합니다.\n");
        Node * n = tag_nt_instr_interpret_load(ast->son->brother, temp_in_rA, temp_in_rB);
        
        return n;

    } else if (casting_type->token.token_number == TYPE_VOID) {
        Node * n = tag_nt_instr_interpret_load(ast->son->brother, temp_in_rA, temp_in_rB);
        
        return n;
    } else if (casting_type_size == original_type_size) {
        Node * n1 = tag_nt_instr_interpret_load(ast->son->brother, temp_in_rA, temp_in_rB);
        Node * n2 = line_maker(TAG_MOV, TAG_TEMP, temp_registration(casting_type), TAG_TEMP, 0, TAG_TEMP, n1->token.token_value);
        n2->token.token_value = n2->son->brother->token.token_value;

        n1->brother = n2;

        Node * n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);

        return n;
    } else if (casting_type_size < original_type_size) {
        Node * n1 = tag_nt_instr_interpret_load(ast->son->brother, temp_in_rA, temp_in_rB);
        Node * n2 = line_maker(TAG_BYTECUT, TAG_TEMP, temp_registration(casting_type), TYPE_BYTEWIDTH, casting_type_size, TAG_TEMP, n1->token.token_value);
        n2->token.token_value = n2->son->brother->token.token_value;

        n1->brother = n2;

        Node * n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);

        return n;
    } else if (casting_type_size > original_type_size) {
        int original_type_signed = original_type->token.token_number;
        Node * n1 = tag_nt_instr_interpret_load(ast->son->brother, temp_in_rA, temp_in_rB);
        Node * n2;
        if (original_type_signed == KW_SIGNED) n2 = line_maker(TAG_SIGNEXT, TAG_TEMP, temp_registration(casting_type), TYPE_BYTEWIDTH, casting_type_size, TAG_TEMP, n1->token.token_value);
        else if (original_type_signed == KW_UNSIGNED || original_type_signed == KW_POINTER) n2 = line_maker(TAG_ZEROEXT, TAG_TEMP, temp_registration(casting_type), TYPE_BYTEWIDTH, casting_type_size, TAG_TEMP, n1->token.token_value);
        n2->token.token_value = n2->son->brother->token.token_value;

        n1->brother = n2;

        Node * n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);

        return n;
        
    }

    return NULL;    // 실제 비트폭 캐스팅 지원 시 확장수정 필요!
}


Node * tag_terminal(Node * ast){
    if ((ast->token.token_number >= 0 && ast->token.token_number < 100) || ast->token.token_number == SEM_SYMBOL || ast->token.token_number == SEM_TYPE) {
        printf("Processing: terminal <%d, %d>\n", ast->token.token_number, ast->token.token_value);

        Node * n = node_maker(NULL, NULL, ast->token.token_number, ast->token.token_value);

        return n;
    } else {
        printf("AST to TAG 과정에서 오류 발생: terminal node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", ast->token.token_number);
        exit(1);
    }
}

Node * tag_symbol(Node * ast){
    printf("enter SEM_SYMBOL\n");
    Symbol_info * symbol = symbol_finder_from_symbol_node(ast);
    if (symbol->is_func == 0) {
        printf("심볼이 변수이다.\n");
        Node * n = node_maker(NULL, NULL, TAG_NOP, ast->token.token_value); /*line_maker(TAG_MOV, TAG_TEMP, ast->token.token_value, TAG_TEMP, 0, TAG_TEMP, ast->token.token_value);
        n->token.token_value = n->son->brother->token.token_value;      */
                


        printf("\tSYMBOL CALL. SYMBOL ID is %d.\n", n->token.token_value);

        return n;
    } else {
        printf("심볼이 함수이다.\n");
        Node * ast_arg_node = ast->brother->son;
        Node * tag_arg_start = NULL;
        Node * tag_arg_last = NULL;

        Node * n1 = node_maker(NULL, NULL, TAG_FUNC_CALL, symbol->name);

        if (ast_arg_node != NULL) {     // 인자가 있는 함수
            tag_arg_start = tag_nt_instr_interpret_load(ast_arg_node, 0, 0);
            tag_arg_last = tag_arg_start;
            ast_arg_node = ast_arg_node->brother;

            while (ast_arg_node != NULL) {
                tag_arg_last->brother = tag_nt_instr_interpret_load(ast_arg_node, 0, 0);
                tag_arg_last = tag_arg_last->brother;
                ast_arg_node = ast_arg_node->brother;
            }

            n1->son = tag_arg_start;
        } 
        
        Node * n2;

        if (symbol->type_tree->son->son->token.token_number != KW_VOID) {
            n2 = node_maker(NULL, NULL, TAG_TEMP, temp_registration(symbol->type_tree->son->son));
        } else {
            n2 = node_maker(NULL, NULL, TAG_TEMP, 0);
        }

        n1->brother = n2;
        
        Node * n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);

        return n;
    }

}

Node * tag_nt_program(Node * ast){
    if (ast->token.token_number == NT_PROGRAM) {
        printf("Processing: tag_nt_program\n");
        Node * x1 = tag_nt_function(ast->son);

        Node * n = node_maker(x1, NULL, TAG_PROGRAM, 0);

        return n;
    } else {
        printf("AST to TAG 과정에서 오류 발생: NT_PROGRAM node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", ast->token.token_number);
        exit(1);
    }
}

Node * tag_nt_function(Node * ast){
    if (ast != NULL && ast->token.token_number == NT_FUNC_DECLR) {
        Node * brother_func = NULL;
        if (ast->brother != NULL && ast->brother->token.token_number == NT_FUNC_DECLR) {
            printf("Processing: brother func declr을 처리합니다.\n");
            brother_func = tag_nt_function(ast->brother);
        }
        if (ast->son->brother->brother->brother == NULL) {
            printf("Processing: tag_nt_function\n");
            printf("Processing: 선언만 있는 함수. TAG tree에 등록되지 않습니다.\n");

            return brother_func;
        } else {
            Symbol_info * func_symbol = symbol_finder_from_symbol_node(ast->son->brother);
            int func_name = func_symbol->name;

            printf("Processing: tag_nt_function\n");
            printf("Processing: 정의가 존재하는 함수. TAG tree에 등록됩니다.\n");
            Node * x1 = tag_nt_param_list(ast->son->brother->brother);
            Node * x2 = tag_nt_block(ast->son->brother->brother->brother, 0, 0);

            /*Node * global;
            if (func_symbol->is_global == 1) {
                printf("Processing: global 함수입니다.\n");
                global = node_maker(NULL, NULL, TAG_GLOBAL, func_name);
            } else {
                printf(" Processing: global이 아닌 함수입니다.\n");
                global = node_maker(NULL, NULL, TAG_GLOBAL, 0);
            }

            global->brother = func_start_label;*/
            x1->brother = x2;

            Node * n = node_maker(x1, brother_func, TAG_FUNCTION, func_name);

            return n;
        }
    } else if (ast == NULL) {
        printf("Processing: tag_nt_function\n모든 함수 처리가 완료되었습니다.\n");
        return NULL;
    } else {
        printf("AST to TAG 과정에서 오류 발생: NT_FUNC_DECLR node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", ast->token.token_number);
        exit(1);
    }
}

Node * tag_nt_param_list(Node * ast){
    if (ast->son->son->token.token_number == SEM_SYMBOL) {
        printf("Processing: tag_nt_param_list\nparam이 있는 함수입니다.\n");
        Node * n = node_maker(NULL, NULL, TAG_PARAM_LIST, 0);
        Node * ast_param = ast->son;
        Node * ast_param_brother;
        Node * tag_param_last;

        if (ast_param != NULL) {
            tag_param_last = node_maker(NULL, NULL, ast_param->son->token.token_number, ast_param->son->token.token_value);
            n->son = tag_param_last;
            ast_param_brother = ast_param->brother;
            while (ast_param_brother != NULL) {
                tag_param_last->brother = node_maker(NULL, NULL, ast_param_brother->son->token.token_number, ast_param_brother->son->token.token_value);
                ast_param_brother = ast_param_brother->brother;
                tag_param_last = tag_param_last->brother;
            }
        }

        bin_tree_printer(n);

        return n;
    } else {
        printf("Processing: tag_nt_param_list\nparam이 없는 함수입니다.\n");
        Node * n = node_maker(NULL, NULL, TAG_PARAM_LIST, 0);
        return n;
    }
}

Node * tag_nt_block(Node * ast, int temp_in_rA, int temp_in_rB){
    if (ast->token.token_number == NT_BLOCK) {
        printf("Processing: tag_nt_block\n");
        if (ast->son != NULL) {
            Node * x1 = tag_nt_instr(ast->son, temp_in_rA, temp_in_rB);

            Node * n = node_maker(x1, NULL, TAG_BLOCK, 0);

            return n;
        } else {
            return node_maker(NULL, NULL, TAG_NOP, 0);
        }
        
    } else {
        printf("AST to TAG 과정에서 오류 발생: NT_BLOCK node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", ast->token.token_number);
        exit(1);
    }
}

Node * tag_nt_instr(Node * ast, int temp_in_rA, int temp_in_rB){
    if (ast->token.token_number == NT_CONTENT) {
        printf("Processing: tag_nt_instr, ast: NT_CONTENT\n");

        if (ast->son != NULL) {
            Node * x1 = tag_nt_instr_interpret_load(ast->son, temp_in_rA, temp_in_rB);
            Node * n = node_maker(x1, NULL, TAG_INSTR, 0);

            if (ast->brother != NULL) {
                Node * n1 = tag_nt_instr(ast->brother, temp_in_rA, temp_in_rB);
                n->brother = n1;
            }

            return n;
        } else {
            if (ast->brother != NULL) {
                Node * n1 = tag_nt_instr(ast->brother, temp_in_rA, temp_in_rB);
                return n1;
            }
            
            return NULL;
        }

    } else if (ast->token.token_number == NT_FUNC_DECLR) {
        printf("Processing: tag_nt_instr, ast: NT_FUNC_DECLR\n");

        if (ast->brother != NULL) {
            Node * n1 = tag_nt_instr(ast->brother, temp_in_rA, temp_in_rB);
            return n1;
        }
            
        return NULL;
    } else {
        printf("AST to TAG 과정에서 오류 발생: NT_CONTENT node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", ast->token.token_number);
        exit(1);
    }
}

Node * tag_nt_instr_interpret_load(Node * ast, int temp_in_rA, int temp_in_rB) {
    Node * n1 = tag_nt_instr_interpreting(ast, temp_in_rA, temp_in_rB);

    Node * n;
    if (n1->token.token_number == TAG_DEREFER) {
        Node * n1_case = n1;
        n1 = n1->son;
        free(n1_case);
        Node * load_node = line_maker(TAG_LOAD, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, 0, TAG_TEMP, n1->token.token_value);
        load_node->token.token_value = load_node->son->brother->token.token_value;
        n1->brother = load_node;
        n = node_maker(n1, NULL, TAG_LINE_SET, load_node->token.token_value);
    } else if (n1->token.token_number == TAG_MEMBER_POS) {
        Node * n1_case = n1;
        n1 = n1->son;
        free(n1_case);

        char offset[12];
        snprintf(offset, sizeof(offset), "%d", n1->brother->token.token_value);
        free(n1->brother);

        Node * load_node = line_maker(TAG_LOAD_WITH_OFFSET, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP_POINTER, n1->token.token_value, NUM_IMM, lexval_manager(offset));
        load_node->token.token_value = load_node->son->brother->token.token_value;
        n1->brother = load_node;
        n = node_maker(n1, NULL, TAG_LINE_SET, load_node->token.token_value);
    } else {
        n = n1;
    }

    return n;
}

    



Node * tag_nt_instr_interpreting(Node * ast, int temp_in_rA, int temp_in_rB){
    if (ast->token.token_number == KW_RETURN) {
        printf("enter KW_RETURN\n");
        Node * n;

        if (ast->brother != NULL) {
            Node * n1 = tag_nt_instr_interpret_load(ast->brother, temp_in_rA, temp_in_rB);
            Node * n2 = line_maker(KW_RETURN, TAG_TEMP, 0, TAG_TEMP, 0, TAG_TEMP, n1->token.token_value);

            n2->token.token_value = n2->son->brother->token.token_value;
            n1->brother = n2;

            n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);
        } else {
            Node * n1 = line_maker(KW_RETURN, TAG_TEMP, 0, TAG_TEMP, 0, TAG_TEMP, 0);
            n = node_maker(n1, NULL, TAG_LINE_SET, n1->token.token_value);
        }
        
        return n;

    } else if (ast->token.token_number == NT_EXP) {
        printf("enter NT_EXP\n");
        // 타입처리
        if (ast->son->token.token_number == SEM_TYPE) {
            printf("SEM_TYPE\n");
            type_regulation(ast->son->son);
        } else if (ast->son->token.token_number == NT_CAST) {
            printf("NT_CAST\n");
            Node * n = tag_nt_cast(ast, temp_in_rA, temp_in_rB);

            return n;
        }
        
        // 연산처리
        if (ast->son->brother->token.token_number == NT_EXP) {
            Node * n1 = tag_nt_instr_interpreting(ast->son->brother, temp_in_rA, temp_in_rB);

            //Node * n = node_maker(n1, NULL, TAG_LINE_SET, n1->token.token_value);

            return n1;
        } else if (ast->son->brother->token.token_number == OP_TILDE || ast->son->brother->token.token_number == OP_NEG) {
            Node * n1 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);
            Node * n2 = tag_nt_instr_interpreting(ast->son, 0, n1->token.token_value);
            n1->brother = n2;           


            Node * n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);

            return n;
        } else if (ast->son->brother->token.token_number == OP_ADD) {
            Node * n1 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);
            Node * n2 = tag_nt_instr_interpret_load(ast->son->brother->brother->brother, temp_in_rA, temp_in_rB);
            Node * n;

            if (symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->token.token_number == KW_POINTER) {
                int n3_temp_id = temp_registration(symbol_finder_from_symbol_id(n2->token.token_value)->type_tree);
                char n3_temp_size[12];
                snprintf(n3_temp_size, sizeof(n3_temp_size), "%d", type_tree_size(symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->son));

                Node * n3 = line_maker(OP_MUL, TAG_TEMP, n3_temp_id, TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager(n3_temp_size));
                n3->token.token_value = n3->son->brother->token.token_value;
                Node * n4 = line_maker(OP_ADD, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n1->token.token_value, TAG_TEMP, n3->token.token_value);
                n4->token.token_value = n4->son->brother->token.token_value;

                n1->brother = n2;
                n2->brother = n3;
                n3->brother = n4;

                n = node_maker(n1, NULL, TAG_LINE_SET, n4->token.token_value);
            } else if (symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->token.token_number == KW_POINTER) {
                int n3_temp_id = temp_registration(symbol_finder_from_symbol_id(n1->token.token_value)->type_tree);
                char n3_temp_size[12];
                snprintf(n3_temp_size, sizeof(n3_temp_size), "%d", type_tree_size(symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->son));

                Node * n3 = line_maker(OP_MUL, TAG_TEMP, n3_temp_id, TAG_TEMP, n1->token.token_value, NUM_IMM, lexval_manager(n3_temp_size));
                n3->token.token_value = n3->son->brother->token.token_value;
                Node * n4 = line_maker(OP_ADD, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n2->token.token_value, TAG_TEMP, n3->token.token_value);
                n4->token.token_value = n4->son->brother->token.token_value;

                n1->brother = n2;
                n2->brother = n3;
                n3->brother = n4;

                n = node_maker(n1, NULL, TAG_LINE_SET, n4->token.token_value);
            } else {
                Node * n3 = tag_nt_instr_interpreting(ast->son, n1->token.token_value, n2->token.token_value);

                n1->brother = n2;
                n2->brother = n3;

                n = node_maker(n1, NULL, TAG_LINE_SET, n3->token.token_value);
            }

            return n;
        } else if (ast->son->brother->token.token_number == OP_SUB) {
            Node * n1 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);
            Node * n2 = tag_nt_instr_interpret_load(ast->son->brother->brother->brother, temp_in_rA, temp_in_rB);
            Node * n;

            if (symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->token.token_number == KW_POINTER && symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->token.token_number != KW_POINTER) {
                int n3_temp_id = temp_registration(symbol_finder_from_symbol_id(n2->token.token_value)->type_tree);
                char n3_temp_size[12];
                snprintf(n3_temp_size, sizeof(n3_temp_size), "%d", type_tree_size(symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->son));

                Node * n3 = line_maker(OP_MUL, TAG_TEMP, n3_temp_id, TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager(n3_temp_size));
                n3->token.token_value = n3->son->brother->token.token_value;
                Node * n4 = line_maker(OP_SUB, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n1->token.token_value, TAG_TEMP, n3->token.token_value);
                n4->token.token_value = n4->son->brother->token.token_value;

                n1->brother = n2;
                n2->brother = n3;
                n3->brother = n4;

                n = node_maker(n1, NULL, TAG_LINE_SET, n4->token.token_value);
            } else if (symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->token.token_number == KW_POINTER && symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->token.token_number == KW_POINTER) {
                Node * n3 = line_maker(OP_SUB, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n1->token.token_value, TAG_TEMP, n2->token.token_value);
                n3->token.token_value = n3->son->brother->token.token_value;

                char n3_temp_size[12];
                snprintf(n3_temp_size, sizeof(n3_temp_size), "%d", type_tree_size(symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->son));

                Node * n4 = line_maker(OP_DIV, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n3->token.token_value, NUM_IMM, lexval_manager(n3_temp_size));
                n4->token.token_value = n4->son->brother->token.token_value;

                n1->brother = n2;
                n2->brother = n3;
                n3->brother = n4;

                n = node_maker(n1, NULL, TAG_LINE_SET, n4->token.token_value);
            } else {
                Node * n3 = tag_nt_instr_interpreting(ast->son, n1->token.token_value, n2->token.token_value);

                n1->brother = n2;
                n2->brother = n3;

                n = node_maker(n1, NULL, TAG_LINE_SET, n3->token.token_value);
            }

            return n;
        } else if (ast->son->brother->token.token_number >= OP_MUL && ast->son->brother->token.token_number <= OP_ASR) {
            Node * n1 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);
            Node * n2 = tag_nt_instr_interpret_load(ast->son->brother->brother->brother, temp_in_rA, temp_in_rB);
            Node * n3 = tag_nt_instr_interpreting(ast->son, n1->token.token_value, n2->token.token_value);

            n1->brother = n2;
            n2->brother = n3;

            Node * n = node_maker(n1, NULL, TAG_LINE_SET, n3->token.token_value);

            return n;
        } else if (ast->son->brother->token.token_number == OP_ASSIGN) {
            Node * n1 = tag_nt_instr_interpreting(ast->son->brother->brother, temp_in_rA, temp_in_rB);
            
            Node * n2 = tag_nt_instr_interpret_load(ast->son->brother->brother->brother, temp_in_rA, temp_in_rB);
            printf("enter OP_ASSIGN\n");        // 인자 1이 lside, 2가 rside.
            
            Node * n3;

            if (n1->token.token_number == TAG_DEREFER) {
                n3 = line_maker(TAG_STORE, TAG_TEMP, n1->token.token_value, TAG_TEMP, 0, TAG_TEMP, n2->token.token_value);
                n3->token.token_value = n2->token.token_value;
                Node * n1_cover = n1;
                n1 = n1->son;
                free(n1_cover);

            } else if (n1->token.token_number == TAG_MEMBER_POS) {
                char offset_str[12];
                snprintf(offset_str, sizeof(offset_str), "%d", n1->son->brother->token.token_value);

                n3 = line_maker(TAG_STORE_WITH_OFFSET, TAG_TEMP_POINTER, n1->son->token.token_value, TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager(offset_str));
                n3->token.token_value = n2->token.token_value;
                Node * n1_cover = n1;
                n1 = n1->son;
                free(n1_cover);
                free(n1->brother);

            } else {
                n3 = line_maker(TAG_MOV, TAG_TEMP, n1->token.token_value, TAG_TEMP, 0, TAG_TEMP, n2->token.token_value);
                n3->token.token_value = n3->son->brother->token.token_value;
            }
            
            n1->brother = n2;
            n2->brother = n3;

            Node * n = node_maker(n1, NULL, TAG_LINE_SET, n3->token.token_value);

            return n;
        } else if (ast->son->brother->token.token_number == OP_DECLR) {
            Node * n1 = tag_nt_instr_interpreting(ast->son->brother->brother, temp_in_rA, temp_in_rB);
            
            Node * n2;
            printf("enter OP_ASSIGN\n");        // 인자 1이 lside, 2가 rside.
            Node * n;
            

            if (ast->son->brother->brother->brother->token.token_number == NT_INIT) {
                n2 = tag_nt_init(ast->son->brother->brother->brother, n1->token.token_value, 0, temp_in_rA, temp_in_rB);
                n = node_maker(n1, NULL, TAG_LINE_SET, 0);

            } else {
                n2 = tag_nt_instr_interpret_load(ast->son->brother->brother->brother, temp_in_rA, temp_in_rB);
                Node * n3 = line_maker(TAG_MOV, TAG_TEMP, n1->token.token_value, TAG_TEMP, 0, TAG_TEMP, n2->token.token_value);
                n3->token.token_value = n3->son->brother->token.token_value;
                n2->brother = n3;
                n = node_maker(n1, NULL, TAG_LINE_SET, n3->token.token_value);
            }
            
            n1->brother = n2;


            return n;
        } else if (ast->son->brother->token.token_number == NUM_INT || ast->son->brother->token.token_number == NUM_LONG || ast->son->brother->token.token_number == NUM_UINT || ast->son->brother->token.token_number == NUM_ULONG) {
            Node * n1 = tag_nt_instr_interpreting(ast->son, temp_in_rA, temp_in_rB);

            return n1;
        } else if (ast->son->brother->token.token_number == OP_LOGIC_NOT) {
            Node * n = line_op_logic_not(ast, temp_in_rA, temp_in_rB);

            return n;
        } else if (ast->son->brother->token.token_number == OP_LOGIC_AND || ast->son->brother->token.token_number == OP_LOGIC_OR) {
            Node * n = line_op_logic_and_or(ast, temp_in_rA, temp_in_rB);

            return n;
        } else if (ast->son->brother->token.token_number >= OP_EQ && ast->son->brother->token.token_number <= OP_GE) {
            Node * n = line_op_comp(ast, temp_in_rA, temp_in_rB);

            return n;
        } else if (ast->son->brother->token.token_number == OP_PRE_INCRE || ast->son->brother->token.token_number == OP_PRE_DECRE) {
            Node * n1 = tag_nt_instr_interpreting(ast->son->brother->brother, temp_in_rA, temp_in_rB);    // value
            Node * n2;
            Node * n3;
            Node * n4;
            Node * n;

            int op = (ast->son->brother->token.token_number == OP_PRE_INCRE) ? OP_ADD : OP_SUB;

            // 주소를 역참조해 증감시키는 경우
            if (n1->token.token_number == TAG_DEREFER || n1->token.token_number == TAG_MEMBER_POS) {
                if (n1->token.token_number == TAG_DEREFER) n2 = line_maker(TAG_LOAD, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, 0, TAG_TEMP, n1->son->token.token_value);   // 주소를 찾아가 저장된 값을 가져와 새 임시변수에 저장한다.
                else if (n1->token.token_number == TAG_MEMBER_POS) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", n1->son->brother->token.token_value);
                    n2 = line_maker(TAG_LOAD_WITH_OFFSET, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP_POINTER, n1->son->token.token_value, NUM_IMM, lexval_manager(offset));
                }
                n2->token.token_value = n2->son->brother->token.token_value;
                

                // 가져온 값이 포인터일 경우, 포인터가 가리키는 타입 크기만큼 증가시킨다.
                if (symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->token.token_number == KW_POINTER) {
                    char n3_temp_size[12];
                    snprintf(n3_temp_size, sizeof(n3_temp_size), "%d", type_tree_size(symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->son));

                    n3 = line_maker(op, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager(n3_temp_size));
                    n3->token.token_value = n3->son->brother->token.token_value;

                // 가져온 값이 포인터가 아닌 일반 타입일 경우, 1만큼 증가시킨다.
                } else {
                    n3 = line_maker(op, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager("1"));
                    n3->token.token_value = n3->son->brother->token.token_value;
                }
                
                // 계산한 값을 피연산자가 가리키는 주소에 저장한다.

                if (n1->token.token_number == TAG_DEREFER) n4 = line_maker(TAG_STORE, TAG_TEMP, n1->token.token_value, TAG_TEMP, 0, TAG_TEMP, n3->token.token_value);
                else if (n1->token.token_number == TAG_MEMBER_POS) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", n1->son->brother->token.token_value);
                    n4 = line_maker(TAG_STORE_WITH_OFFSET, TAG_TEMP_POINTER, n1->token.token_value, TAG_TEMP, n3->token.token_value, NUM_IMM, lexval_manager(offset));
                }
                n4->token.token_value = n3->token.token_value;

                // 사용 완료한 Derefer 노드 제거
                if (n1->token.token_number == TAG_MEMBER_POS) free(n1->son->brother);
                Node * n1_cover = n1;
                n1 = n1->son;
                free(n1_cover);

                n1->brother = n2;
                n2->brother = n3;
                n3->brother = n4;

                n = node_maker(n1, NULL, TAG_LINE_SET, n4->token.token_value);
                
            // 변수에 직접 저장된 값을 증감시키는 경우
            } else {
                if (symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->token.token_number == KW_POINTER) {
                    char n3_temp_size[12];
                    snprintf(n3_temp_size, sizeof(n3_temp_size), "%d", type_tree_size(symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->son));

                    n3 = line_maker(op, TAG_TEMP, n1->token.token_value, TAG_TEMP, n1->token.token_value, NUM_IMM, lexval_manager(n3_temp_size));
                    n3->token.token_value = n3->son->brother->token.token_value;
                } else {
                    n3 = line_maker(op, TAG_TEMP, n1->token.token_value, TAG_TEMP, n1->token.token_value, NUM_IMM, lexval_manager("1"));
                    n3->token.token_value = n3->son->brother->token.token_value;
                }


                n1->brother = n3;
                n = node_maker(n1, NULL, TAG_LINE_SET, n1->token.token_value);
            }

            
            return n;
        } else if (ast->son->brother->token.token_number == OP_POST_INCRE || ast->son->brother->token.token_number == OP_POST_DECRE) {
            Node * n1 = tag_nt_instr_interpreting(ast->son->brother->brother, temp_in_rA, temp_in_rB);    // value
            Node * n2;
            Node * n3;
            Node * n4;
            Node * n;

            int op = (ast->son->brother->token.token_number == OP_POST_INCRE) ? OP_ADD : OP_SUB;

            // 주소를 역참조해 증감시키는 경우
            if (n1->token.token_number == TAG_DEREFER || n1->token.token_number == TAG_MEMBER_POS) {
                if (n1->token.token_number == TAG_DEREFER) n2 = line_maker(TAG_LOAD, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, 0, TAG_TEMP, n1->son->token.token_value);   // 주소를 찾아가 저장된 값을 가져와 새 임시변수에 저장한다.
                else if (n1->token.token_number == TAG_MEMBER_POS) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", n1->son->brother->token.token_value);
                    n2 = line_maker(TAG_LOAD_WITH_OFFSET, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP_POINTER, n1->son->token.token_value, NUM_IMM, lexval_manager(offset));
                }
                n2->token.token_value = n2->son->brother->token.token_value;

                if (symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->token.token_number == KW_POINTER) {
                    char n3_temp_size[12];
                    snprintf(n3_temp_size, sizeof(n3_temp_size), "%d", type_tree_size(symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->son));

                    n3 = line_maker(op, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager(n3_temp_size));
                    n3->token.token_value = n3->son->brother->token.token_value;
                } else {
                    n3 = line_maker(op, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager("1"));
                    n3->token.token_value = n3->son->brother->token.token_value;
                }

                if (n1->token.token_number == TAG_DEREFER) n4 = line_maker(TAG_STORE, TAG_TEMP, n1->token.token_value, TAG_TEMP, 0, TAG_TEMP, n3->token.token_value);
                else if (n1->token.token_number == TAG_MEMBER_POS) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", n1->son->brother->token.token_value);
                    n4 = line_maker(TAG_STORE_WITH_OFFSET, TAG_TEMP_POINTER, n1->token.token_value, TAG_TEMP, n3->token.token_value, NUM_IMM, lexval_manager(offset));
                }
                n4->token.token_value = n3->token.token_value;
                if (n1->token.token_number == TAG_MEMBER_POS) free(n1->son->brother);
                Node * n1_cover = n1;
                n1 = n1->son;
                free(n1_cover);

                n1->brother = n2;
                n2->brother = n3;
                n3->brother = n4;

                // 후위증감이므로 결과값은 더하기 전 값인 n2를 사용한다.
                n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);

            // 변수에 직접 저장된 값을 증감시키는 경우
            } else {
                // 후위증감 결과값으로 사용하기 위해, 초기값을 새 임시변수에 복사해 저장해둔다.
                n2 = line_maker(TAG_MOV, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, 0, TAG_TEMP, n1->token.token_value);
                n2->token.token_value = n2->son->brother->token.token_value;

                if (symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->token.token_number == KW_POINTER) {
                    char n3_temp_size[12];
                    snprintf(n3_temp_size, sizeof(n3_temp_size), "%d", type_tree_size(symbol_finder_from_symbol_id(n1->token.token_value)->type_tree->son));

                    n3 = line_maker(op, TAG_TEMP, n1->token.token_value, TAG_TEMP, n1->token.token_value, NUM_IMM, lexval_manager(n3_temp_size));
                    n3->token.token_value = n3->son->brother->token.token_value;
                } else {
                    n3 = line_maker(op, TAG_TEMP, n1->token.token_value, TAG_TEMP, n1->token.token_value, NUM_IMM, lexval_manager("1"));
                    n3->token.token_value = n3->son->brother->token.token_value;
                }

                n1->brother = n2;
                n2->brother = n3;

                n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);
            }



            
            return n;
        } else if (ast->son->brother->token.token_number == OP_QUESTION) {
            printf("enter line_op_question\n");
            Node * n = line_op_question(ast, temp_in_rA, temp_in_rB);

            return n;
        } else if (ast->son->brother->token.token_number == OP_DEREFER) {
            printf("enter line_op_derefer\n");
            Node * n1 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);

            Node * n = node_maker(n1, NULL, TAG_DEREFER, n1->token.token_value);

            return n;
        } else if (ast->son->brother->token.token_number == OP_ADDROF) {
            printf("enter line_op_addrof\n");
            Node * n1 = tag_nt_instr_interpreting(ast->son->brother->brother, temp_in_rA, temp_in_rB);

            if (n1->token.token_number == TAG_DEREFER) {
                Node * n1_son = n1->son;
                Node * n2 = line_maker(TAG_MOV, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, 0, TAG_TEMP, n1_son->token.token_value);
                n2->token.token_value = n2->son->brother->token.token_value;
                n1_son->brother = n2;

                Node * n = node_maker(n1_son, NULL, TAG_LINE_SET, n2->token.token_value);
                free(n1);
                return n;
            } else if (n1->token.token_number == TAG_MEMBER_POS) {
                int n1_offset = n1->son->brother->token.token_value;
                char offset[12];
                snprintf(offset, sizeof(offset), "%d", n1_offset);
                
                Node * n1_son = n1->son;
                Node * n2 = line_maker(TAG_GET_ADDR, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, 0, TAG_TEMP_POINTER, n1_son->token.token_value);
                n2->token.token_value = n2->son->brother->token.token_value;
                Node * n3 = line_maker(OP_ADD, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager(offset));
                n3->token.token_value = n3->son->brother->token.token_value;

                free(n1->son->brother);
                n1_son->brother = n2;
                n2->brother = n3;

                Node * n = node_maker(n1_son, NULL, TAG_LINE_SET, n3->token.token_value);
                free(n1);
                return n;
            } else {
                Node * n2 = line_maker(TAG_GET_ADDR, TAG_TEMP, temp_registration(ast->son->son), TAG_TEMP, 0, TAG_TEMP_POINTER, n1->token.token_value);
                n2->token.token_value = n2->son->brother->token.token_value;
                n1->brother = n2;

                Node * n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);
                return n;
            }
        } else if (ast->son->brother->token.token_number == NT_ARRAY_EXP) {
            printf("enter line_nt_array_exp\n");
            Node * n1 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);
            Node * n2 = tag_nt_instr_interpret_load(ast->son->brother->brother->brother, temp_in_rA, temp_in_rB);

            int n3_temp_id = temp_registration(symbol_finder_from_symbol_id(n2->token.token_value)->type_tree);
            char n3_temp_size[12];
            snprintf(n3_temp_size, sizeof(n3_temp_size), "%d", type_tree_size(ast->son->son));

            Node * n3 = line_maker(OP_MUL, TAG_TEMP, n3_temp_id, TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager(n3_temp_size));
            n3->token.token_value = n3->son->brother->token.token_value;
            Node * n4 = line_maker(OP_ADD, TAG_TEMP, temp_registration(ast->son->brother->brother->son->son), TAG_TEMP, n1->token.token_value, TAG_TEMP, n3->token.token_value);
            n4->token.token_value = n4->son->brother->token.token_value;

            n1->brother = n2;
            n2->brother = n3;
            n3->brother = n4;

            Node * n = node_maker(n1, NULL, TAG_LINE_SET, n4->token.token_value);
            Node * n_derefer = node_maker(n, NULL, TAG_DEREFER, n->token.token_value);

            return n_derefer;
        } else if (ast->son->brother->token.token_number == KW_SIZEOF) {
            int type_size = type_tree_size(ast->son->brother->brother->son->son);
            char type_size_str[12];
            snprintf(type_size_str, sizeof(type_size_str), "%d", type_size);

            int return_val_temp = temp_registration(ast->son->son); // size 값 저장.
            Node * n1 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, NUM_IMM, lexval_manager (type_size_str));   // size를 temp에 mov
            n1->token.token_value = n1->son->brother->token.token_value;

            Node * n = node_maker(n1, NULL, TAG_LINE_SET, n1->token.token_value);
            return n;

        } else if (ast->son->brother->token.token_number == NT_DOT) {
            printf("enter line_nt_dot\n");
            Node * n1 = tag_nt_instr_interpreting(ast->son->brother->brother, temp_in_rA, temp_in_rB);

            Struct_info * str = struct_finder_from_struct_id(ast->son->brother->brother->son->son->token.token_value);
            Str_mem_info * member = member_finder_from_struct_using_member_name(str, ast->son->brother->brother->brother->token.token_value);
            int offset = member->offset;

            

            if (n1->token.token_number == TAG_MEMBER_POS) {
                n1->son->brother->token.token_value += offset;
                return n1;
            } else if (n1->token.token_number == TAG_DEREFER) {
                Node * n1_content = n1->son;
                free(n1);

                Node * pointer_type = node_maker(ast->son->son, NULL, KW_POINTER, 0);
                int n2_temp_id = temp_registration(pointer_type);
                free (pointer_type);

                char n2_offset[12];
                snprintf(n2_offset, sizeof(n2_offset), "%d", offset);

                Node * n2 = line_maker(OP_ADD, TAG_TEMP, n2_temp_id, TAG_TEMP, n1_content->token.token_value, NUM_IMM, lexval_manager(n2_offset));
                n2->token.token_value = n2->son->brother->token.token_value;

                n1_content->brother = n2;

                Node * n = node_maker(n1_content, NULL, TAG_LINE_SET, n2->token.token_value);
                Node * n_d = node_maker(n, NULL, TAG_DEREFER, n->token.token_value);
                return n_d;
            } else {
                Node * n2 = node_maker(NULL, NULL, TAG_NOP, offset);
                n1->brother = n2;
                Node * n = node_maker(n1, NULL, TAG_MEMBER_POS, n1->token.token_value);
                return n;
            }

            

            
        } else if (ast->son->brother->token.token_number == NT_ARROW) {
            printf("enter line_nt_arrow\n");
            
            Node * n1 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);

            Struct_info * str = struct_finder_from_struct_id(ast->son->brother->brother->son->son->son->token.token_value);
            Str_mem_info * member = member_finder_from_struct_using_member_name(str, ast->son->brother->brother->brother->token.token_value);
            int offset = member->offset;

            Node * pointer_type = node_maker(ast->son->son, NULL, KW_POINTER, 0);
            int n2_temp_id = temp_registration(pointer_type);
            free (pointer_type);
                
            char n2_offset[12];
            snprintf(n2_offset, sizeof(n2_offset), "%d", offset);

            Node * n2 = line_maker(OP_ADD, TAG_TEMP, n2_temp_id, TAG_TEMP, n1->token.token_value, NUM_IMM, lexval_manager(n2_offset));
            n2->token.token_value = n2->son->brother->token.token_value;

            n1->brother = n2;

            Node * n = node_maker(n1, NULL, TAG_LINE_SET, n2->token.token_value);
            Node * n_d = node_maker(n, NULL, TAG_DEREFER, n->token.token_value);
            return n_d;

        // Symbol일 경우
        } else if (ast->son->brother->token.token_number == SEM_SYMBOL) {
            return tag_symbol(ast->son->brother);
        } else {
            printf("EXP로 허용되지 않는 토큰 입력: <%d, %d>\n", ast->son->brother->token.token_number, ast->son->brother->token.token_value);
            exit(1);
        }

        if (ast->son->token.token_number == NT_CAST) {
            
        }


    } else if (ast->token.token_number == KW_IF) {
        printf("enter KW_IF\n");
        Node * n = line_if(ast, temp_in_rA, temp_in_rB);

        return n;

    } else if (ast->token.token_number == KW_GOTO) {
        printf("enter KW_GOTO\n");
        Node * n = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, ast->token.token_value);

        printf("\tGOTO line. always goto LABEL ID %d.\n", ast->token.token_value);

        return n;
        
    } else if (ast->token.token_number == NT_LABEL) {
        printf("enter NT_LABEL\n");
        Node * n1 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, ast->token.token_value, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: end
        n1->token.token_value = n1->son->brother->token.token_value;
        Node * n2 = tag_nt_instr_interpret_load(ast->brother, temp_in_rA, temp_in_rB);

        n1->brother = n2;

        Node * n = node_maker(n1, NULL, TAG_LINE_SET, n1->token.token_value);

        printf("\tLABEL MAKE. LABEL ID is %d.\n", ast->token.token_value);

        return n;
    } else if (ast->token.token_number == KW_WHILE) {
        printf("enter KW_WHILE\n");
        Node * n = line_while(ast->son, temp_in_rA, temp_in_rB);

        return n;

    } else if (ast->token.token_number == KW_DO) {
        printf("enter KW_DO\n");
        Node * n = line_do(ast->son, temp_in_rA, temp_in_rB);

        return n;

    } else if (ast->token.token_number == KW_FOR) {
        printf("enter KW_FOR\n");
        Node * n = line_for(ast->son->son, temp_in_rA, temp_in_rB);

        return n;



        

    // *** 트리 밑바닥 ***
    } else if (ast->token.token_number == NT_CONTENT) {
        if (ast->son != NULL) {
            Node * n = tag_nt_instr_interpreting(ast->son, temp_in_rA, temp_in_rB);   
            return n;
        } else {
            Node * n = node_maker(NULL, NULL, TAG_NOP, 0);
            return n;
        }
        
    } else if (ast->token.token_number == NT_BLOCK) {
        Node * n = tag_nt_block(ast, temp_in_rA, temp_in_rB);   
        return n;

    // continue 일 경우
    } else if (ast->token.token_number == KW_CONTINUE) {
        Node * n = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, temp_in_rA);
        printf("\n\n\n\n\n\n CONTINUE LABEL IS: %d\n\n\n\n\n", temp_in_rA);
        return n;

    // break 일 경우
    } else if (ast->token.token_number == KW_BREAK) {
        Node * n = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, temp_in_rB);
        return n;
    } else if (ast->token.token_number == KW_SWITCH) {
        Node * n = line_switch(ast, temp_in_rA, temp_in_rB);
        return n;
    } else if (ast->token.token_number == KW_CASE) {
        Node * n1 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, ast->token.token_value, TAG_TEMP, 0, TAG_TEMP, 0);
        n1->token.token_value = n1->son->brother->token.token_value;
        Node * n2 = tag_nt_instr_interpret_load(ast->brother, temp_in_rA, temp_in_rB);

        n1->brother = n2;

        Node * n = node_maker(n1, NULL, TAG_LINE_SET, n1->token.token_value);
        
        return n;
    } else if (ast->token.token_number == KW_DEFAULT) {
        Node * n1 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, ast->token.token_value, TAG_TEMP, 0, TAG_TEMP, 0);
        n1->token.token_value = n1->son->brother->token.token_value;
        Node * n2 = tag_nt_instr_interpret_load(ast->brother, temp_in_rA, temp_in_rB);

        n1->brother = n2;

        Node * n = node_maker(n1, NULL, TAG_LINE_SET, n1->token.token_value);
        return n;

    // NUM일 경우
    } else if (ast->brother->token.token_number == NUM_INT) {
        printf("enter NUM_INT\n");
        Node * n = line_maker(TAG_MOV, TAG_TEMP, temp_registration(ast->son), TAG_TEMP, 0, NUM_IMM, ast->brother->token.token_value);
                
        n->token.token_value = n->son->brother->token.token_value;

        printf("\tINSTR: %d temp.%d %d\n", n->son->token.token_number, n->son->brother->token.token_value, n->son->brother->brother->brother->token.token_value);

        return n;

    } else if (ast->brother->token.token_number == NUM_LONG) {
        printf("enter NUM_LONG\n");
        Node * n = line_maker(TAG_MOV, TAG_TEMP, temp_registration(ast->son), TAG_TEMP, 0, NUM_IMM, ast->brother->token.token_value);
                
        n->token.token_value = n->son->brother->token.token_value;

        printf("\tINSTR: %d temp.%d %d\n", n->son->token.token_number, n->son->brother->token.token_value, n->son->brother->brother->brother->token.token_value);

        return n;

    } else if (ast->brother->token.token_number == NUM_UINT) {
        printf("enter NUM_UINT\n");
        Node * n = line_maker(TAG_MOV, TAG_TEMP, temp_registration(ast->son), TAG_TEMP, 0, NUM_IMM, ast->brother->token.token_value);
                
        n->token.token_value = n->son->brother->token.token_value;

        printf("\tINSTR: %d temp.%d %d\n", n->son->token.token_number, n->son->brother->token.token_value, n->son->brother->brother->brother->token.token_value);

        return n;

    } else if (ast->brother->token.token_number == NUM_ULONG) {
        printf("enter NUM_ULONG\n");
        Node * n = line_maker(TAG_MOV, TAG_TEMP, temp_registration(ast->son), TAG_TEMP, 0, NUM_IMM, ast->brother->token.token_value);
                
        n->token.token_value = n->son->brother->token.token_value;

        printf("\tINSTR: %d temp.%d %d\n", n->son->token.token_number, n->son->brother->token.token_value, n->son->brother->brother->brother->token.token_value);

        return n;

    // 단항 연산자일 경우 (OP_TILDE, OP_NEG)
    } else if (ast->brother->token.token_number == OP_TILDE || ast->brother->token.token_number == OP_NEG) {
        printf("enter OP_%d\n", ast->brother->token.token_number);
        Node * n = line_maker(ast->brother->token.token_number, TAG_TEMP, temp_registration(ast->son), TAG_TEMP, 0, TAG_TEMP, temp_in_rB);
        
        n->token.token_value = n->son->brother->token.token_value;

        return n;

    // 이항 연산자일 경우 (OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MOD, OP_AND, OP_OR, OP_XOR, OP_SHL)
    } else if (ast->brother->token.token_number >= OP_ADD && ast->brother->token.token_number <= OP_SHL) {
        printf("enter OP_%d\n", ast->brother->token.token_number);
        Node * n = line_maker(ast->brother->token.token_number, TAG_TEMP, temp_registration(ast->son), TAG_TEMP, temp_in_rA, TAG_TEMP, temp_in_rB);
        
        n->token.token_value = n->son->brother->token.token_value;

        return n;

    // ASR 연산자일 경우
    } else if (ast->brother->token.token_number == OP_ASR) {
        if (ast->son->token.token_number == KW_UNSIGNED) {
            printf("enter unsigned asr: OP_LSR\n");
            Node * n = line_maker(OP_LSR, TAG_TEMP, temp_registration(ast->son), TAG_TEMP, temp_in_rA, TAG_TEMP, temp_in_rB);
            
            n->token.token_value = n->son->brother->token.token_value;

            return n;
        } else if (ast->son->token.token_number == KW_SIGNED) {
            printf("enter signed asr: OP_ASR\n");
            Node * n = line_maker(OP_ASR, TAG_TEMP, temp_registration(ast->son), TAG_TEMP, temp_in_rA, TAG_TEMP, temp_in_rB);
            
            n->token.token_value = n->son->brother->token.token_value;

            return n;
        }
        

    // ASSIGN 연산자일 경우
    } else if (ast->brother->token.token_number == OP_ASSIGN) {
        printf("enter OP_ASSIGN\n");        // 인자 1이 lside, 2가 rside.
        Node * n = line_maker(TAG_MOV, TAG_TEMP, temp_in_rA, TAG_TEMP, 0, TAG_TEMP, temp_in_rB);
        
        n->token.token_value = n->son->brother->token.token_value;

        return n;

    // Symbol일 경우
    } else if (ast->brother->token.token_number == SEM_SYMBOL) {
        printf("enter SEM_SYMBOL\n");
        Node * n = node_maker(NULL, NULL, TAG_NOP, ast->brother->token.token_value); // 심볼 ID를 기록해두는 라인.
                

        printf("\tSYMBOL CALL. SYMBOL ID is %d.\n", n->token.token_value);

        return n;

    } else {
        printf("AST to TAG 과정에서 오류 발생: Instruction node들을 처리해야 하지만, instr에 해당하지 않는 노드가 입력되었습니다. 입력 노드: %d\n", ast->token.token_number);
        exit(1);
    }
}



Node * tag_nt_init (Node * node, int dst, int offset, int temp_in_rA, int temp_in_rB)
{
    if (node->son->son->token.token_number == TYPE_ARRAY) {
        int init_count = atoi(lexval_finder(node->son->son->token.token_value));
        Node * cur_init = node->son->brother;

        Node * tag_tree = node_maker(NULL, NULL, TAG_LINE_SET, 0);
        Node * cur_tagtree = tag_tree;

        for (int i = 0; i < init_count; i++) {
            int cur_offset = offset + type_tree_size(node->son->son->son) * i;
            if (cur_init->token.token_number == NT_INIT || cur_init->token.token_number == KW_STRUCT) {
                cur_tagtree->brother = tag_nt_init(cur_init, dst, cur_offset, temp_in_rA, temp_in_rB);
            } else {
                Node * single_init = tag_nt_instr_interpret_load(cur_init, temp_in_rA, temp_in_rB);
                char offset_str[12];
                snprintf(offset_str, sizeof(offset_str), "%d", cur_offset);
                Node * copy_offser_line = line_maker(TAG_STORE_WITH_OFFSET, TAG_TEMP_POINTER, dst, TAG_TEMP, single_init->token.token_value, NUM_IMM, lexval_manager(offset_str));
                single_init->brother = copy_offser_line;

                cur_tagtree->brother = node_maker(single_init, NULL, TAG_LINE_SET, 0);
            }

            cur_init = cur_init->brother;
            cur_tagtree = cur_tagtree->brother;
        }

        cur_tagtree = tag_tree->brother;
        free(tag_tree);

        Node * n = node_maker(cur_tagtree, NULL, TAG_LINE_SET, 0);

        return n;
    } else if (node->son->son->token.token_number == KW_STRUCT) {
        Node * cur_init = node->son->brother;

        Node * tag_tree = node_maker(NULL, NULL, TAG_LINE_SET, 0);
        Node * cur_tagtree = tag_tree;
        Str_mem_info * cur_member = struct_finder_from_struct_id(node->son->son->token.token_value)->members;

        while (cur_member != NULL) {
            int cur_offset = offset + cur_member->offset;
            if (cur_init->token.token_number == NT_INIT || cur_init->token.token_number == KW_STRUCT) {
                cur_tagtree->brother = tag_nt_init(cur_init, dst, cur_offset, temp_in_rA, temp_in_rB);
            } else {
                Node * single_init = tag_nt_instr_interpret_load(cur_init, temp_in_rA, temp_in_rB);
                char offset_str[12];
                snprintf(offset_str, sizeof(offset_str), "%d", cur_offset);
                Node * copy_offser_line = line_maker(TAG_STORE_WITH_OFFSET, TAG_TEMP_POINTER, dst, TAG_TEMP, single_init->token.token_value, NUM_IMM, lexval_manager(offset_str));
                single_init->brother = copy_offser_line;

                cur_tagtree->brother = node_maker(single_init, NULL, TAG_LINE_SET, 0);
            }

            cur_init = cur_init->brother;
            cur_member = cur_member->next_mem;
            cur_tagtree = cur_tagtree->brother;
        }

        cur_tagtree = tag_tree->brother;
        free(tag_tree);

        Node * n = node_maker(cur_tagtree, NULL, TAG_LINE_SET, 0);

        return n;
    }
    
}


Node * line_op_logic_not(Node * ast, int temp_in_rA, int temp_in_rB)
{
    int return_val_temp;


    return_val_temp = temp_registration(ast->son->son); // true/false값 저장.
    Node * n1 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, NUM_IMM, lexval_manager ("1"));   // true, return 1
    Node * n2 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);           // e1 calc
    Node * n3 = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager ("0"));  // comparing, setcc
    Node * n5 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, NUM_IMM, lexval_manager ("0"));   // false, return 0
    Node * n6 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: end
    n6->token.token_value = n6->son->brother->token.token_value;
            
    Node * n4 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n6->token.token_value);

    n1->brother = n2;
    n2->brother = n3;
    n3->brother = n4;
    n4->brother = n5;
    n5->brother = n6;

    Node * n = node_maker(n1, NULL, TAG_LINE_SET, return_val_temp);

    return n;
}

Node * line_op_logic_and_or(Node * ast, int temp_in_rA, int temp_in_rB)
{
    int return_val_temp;

    Node * n2 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);           // e1 calc
    Node * n5 = tag_nt_instr_interpret_load(ast->son->brother->brother->brother, temp_in_rA, temp_in_rB);  // e2 calc

    Node * n9 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: end
    n9->token.token_value = n9->son->brother->token.token_value;

    return_val_temp = temp_registration(ast->son->son); // true/false값 저장.

    Node * n8;
    Node * n1;
    Node * n4;
    Node * n7;

    if (ast->son->brother->token.token_number == OP_LOGIC_AND){
        n8 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, NUM_IMM, lexval_manager ("1"));   // true, return 1
        n1 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, NUM_IMM, lexval_manager ("0"));   // false, return 0
        n4 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n9->token.token_value);    // e1 branch, to end
        n7 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n9->token.token_value);    // e2 branch, to end
    } else {
        n8 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, NUM_IMM, lexval_manager ("0"));   // true, return 0
        n1 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, NUM_IMM, lexval_manager ("1"));   // false, return 1
        n4 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_NE, TAG_LABEL, n9->token.token_value);    // e1 branch, to end
        n7 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_NE, TAG_LABEL, n9->token.token_value);    // e2 branch, to end
    }
            
    n8->token.token_value = n8->son->brother->token.token_value;
    n1->token.token_value = n1->son->brother->token.token_value;
            

    Node * n3 = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n2->token.token_value, NUM_IMM, lexval_manager ("0"));  // comparing, setcc
    Node * n6 = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n5->token.token_value, NUM_IMM, lexval_manager ("0"));  // comparing, setcc
            

    n1->brother = n2;
    n2->brother = n3;
    n3->brother = n4;
    n4->brother = n5;
    n5->brother = n6;
    n6->brother = n7;
    n7->brother = n8;
    n8->brother = n9;

    Node * n = node_maker(n1, NULL, TAG_LINE_SET, return_val_temp);

    return n;
}

Node * line_op_comp(Node * ast, int temp_in_rA, int temp_in_rB)
{
    int return_val_temp;


    return_val_temp = temp_registration(ast->son->son); // true/false값 저장.
    Node * n1 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, NUM_IMM, lexval_manager ("1"));   // true, return 1
    Node * n2 = tag_nt_instr_interpret_load(ast->son->brother->brother, temp_in_rA, temp_in_rB);           // e1 calc
    Node * n3 = tag_nt_instr_interpret_load(ast->son->brother->brother->brother, temp_in_rA, temp_in_rB);  // e2 calc
    Node * n4 = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n2->token.token_value, TAG_TEMP, n3->token.token_value);  // comparing, setcc
            
    Node * n6 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, NUM_IMM, lexval_manager ("0"));   // false, return 0
    Node * n7 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: end
    n7->token.token_value = n7->son->brother->token.token_value;

    Node * n5;

    if (symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->token.token_number == KW_UNSIGNED || symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->token.token_number == KW_POINTER) {
        switch (ast->son->brother->token.token_number) {    // if hit, branch to end
            case (OP_EQ):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_NE):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_NE, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_LT):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_LO, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_GT):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_HI, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_LE):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_LS, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_GE):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_HS, TAG_LABEL, n7->token.token_value);
                break;

            default:
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, n7->token.token_value);
                break;
                            
        }
    } else if (symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->token.token_number == KW_SIGNED) {
        switch (ast->son->brother->token.token_number) {    // if hit, branch to end
            case (OP_EQ):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_NE):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_NE, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_LT):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_LT, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_GT):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_GT, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_LE):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_LE, TAG_LABEL, n7->token.token_value);
                break;
                        
            case (OP_GE):
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_GE, TAG_LABEL, n7->token.token_value);
                break;

            default:
                n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, n7->token.token_value);
                break;
                            
        }
    } else {
        printf("오류!!!!!!! 잘못된 타입이 op_comp에 들어왔음. 타입넘버: %d\n", symbol_finder_from_symbol_id(n2->token.token_value)->type_tree->token.token_number);
        exit(1);
    }
    
            

    n1->brother = n2;
    n2->brother = n3;
    n3->brother = n4;
    n4->brother = n5;
    n5->brother = n6;
    n6->brother = n7;

    Node * n = node_maker(n1, NULL, TAG_LINE_SET, return_val_temp);

    return n;
}

Node * line_if(Node * ast, int temp_in_rA, int temp_in_rB)
{
    Node * n1 = tag_nt_instr_interpret_load(ast->son, temp_in_rA, temp_in_rB);           // 분기 조건 계산
    Node * n2 = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n1->token.token_value, NUM_IMM, lexval_manager ("0"));  // 분기 조건을 0과 비교, setcc
    Node * n4 = tag_nt_instr_interpret_load(ast->son->brother, temp_in_rA, temp_in_rB);           // then 수행
    
    Node * n6 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: then_end
    n6->token.token_value = n6->son->brother->token.token_value;

    Node * n3 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n6->token.token_value);   // 분기 조건이 false인 경우. then의 끝으로 이동한다.
    
    n1->brother = n2;
    n2->brother = n3;
    n3->brother = n4;
    n4->brother = n6;

    //printf("ast->brother->brother->brother->token.token_number: %d\n\n\n\n\n", ast->brother->brother->brother->token.token_number);
    if(ast->brother != NULL && ast->brother->token.token_number == NT_ELSE) {
        Node * n7 = tag_nt_instr_interpret_load(ast->brother->son, temp_in_rA, temp_in_rB);           // else 수행
        Node * n8 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: else_end
        n8->token.token_value = n8->son->brother->token.token_value;
        Node * n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, n8->token.token_value);   // else가 존재하며, then을 수행한 경우. else의 끝으로 이동한다.
        
        n1->brother = n2;
        n2->brother = n3;
        n3->brother = n4;
        n4->brother = n5;
        n5->brother = n6;
        n6->brother = n7;
        n7->brother = n8;
    }

    Node * n = node_maker(n1, NULL, TAG_LINE_SET, 0);
    return n;
}

Node * line_op_question(Node * ast, int temp_in_rA, int temp_in_rB)
{
    Node * n;
    if (ast->son->son->token.token_number != KW_VOID && ast->son->son->token.token_number != TYPE_VOID) {
        int return_val_temp = temp_registration(ast->son->son); // true/false값 저장.

        Node * op = ast->son->brother;

        Node * n1 = tag_nt_instr_interpret_load(op->brother, temp_in_rA, temp_in_rB);           // 분기 조건 계산
        Node * n2 = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n1->token.token_value, NUM_IMM, lexval_manager ("0"));  // 분기 조건을 0과 비교, setcc
        
        Node * n4 = tag_nt_instr_interpret_load(op->brother->brother, temp_in_rA, temp_in_rB);           // then 수행
        Node * n5 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, TAG_TEMP, n4->token.token_value);   // then 결과 저장

        Node * n7 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: then_end
        n7->token.token_value = n7->son->brother->token.token_value;

        Node * n3 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n7->token.token_value);   // 분기 조건이 false인 경우. then의 끝으로 이동한다.
        
        Node * n8 = tag_nt_instr_interpret_load(op->brother->brother->brother, temp_in_rA, temp_in_rB);           // else 수행
        Node * n9 = line_maker(TAG_MOV, TAG_TEMP, return_val_temp, TAG_TEMP, 0, TAG_TEMP, n8->token.token_value);   // else 결과 저장
        Node * n10 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: else_end
        n10->token.token_value = n10->son->brother->token.token_value;

        Node * n6 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, n10->token.token_value);   // then을 수행한 경우. else의 끝으로 이동한다.
        
        n1->brother = n2;
        n2->brother = n3;
        n3->brother = n4;
        n4->brother = n5;
        n5->brother = n6;
        n6->brother = n7;
        n7->brother = n8;
        n8->brother = n9;
        n9->brother = n10;

        // int return_val_temp = n1->token.token_value ? n4->token.token_value : n7 ->token.token_value;
        // token_value는 값이 담긴 위치이지, 값이 아니다. 따라서 조건으로 두면 안 된다.
        n = node_maker(n1, NULL, TAG_LINE_SET, return_val_temp);

    } else {    // type이 void일 경우, return temp도 없고 결과값 mov도 없이 연산만 진행한다.
        Node * op = ast->son->brother;

        Node * n1 = tag_nt_instr_interpret_load(op->brother, temp_in_rA, temp_in_rB);           // 분기 조건 계산
        Node * n2 = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n1->token.token_value, NUM_IMM, lexval_manager ("0"));  // 분기 조건을 0과 비교, setcc
        
        Node * n4 = tag_nt_instr_interpret_load(op->brother->brother, temp_in_rA, temp_in_rB);           // then 수행

        Node * n7 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: then_end
        n7->token.token_value = n7->son->brother->token.token_value;

        Node * n3 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n7->token.token_value);   // 분기 조건이 false인 경우. then의 끝으로 이동한다.
        
        Node * n8 = tag_nt_instr_interpret_load(op->brother->brother->brother, temp_in_rA, temp_in_rB);           // else 수행
        Node * n10 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: else_end
        n10->token.token_value = n10->son->brother->token.token_value;

        Node * n6 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, n10->token.token_value);   // then을 수행한 경우. else의 끝으로 이동한다.
        
        n1->brother = n2;
        n2->brother = n3;
        n3->brother = n4;
        n4->brother = n6;
        n6->brother = n7;
        n7->brother = n8;
        n8->brother = n10;

        // int return_val_temp = n1->token.token_value ? n4->token.token_value : n7 ->token.token_value;
        // token_value는 값이 담긴 위치이지, 값이 아니다. 따라서 조건으로 두면 안 된다.
        n = node_maker(n1, NULL, TAG_LINE_SET, 0);
    }
    

    return n;
}

Node * line_while(Node * ast, int temp_in_rA, int temp_in_rB) 
{
    Node * n1 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: while_start
    n1->token.token_value = n1->son->brother->token.token_value;
    Node * n2 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: continue_out
    n2->token.token_value = n2->son->brother->token.token_value;
    Node * n8 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: while_end
    n8->token.token_value = n8->son->brother->token.token_value;
    Node * n9 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: break_out
    n9->token.token_value = n9->son->brother->token.token_value;

    Node * n3 = tag_nt_instr_interpret_load(ast, 0, 0);     // condition 수행
    Node * n4 = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n3->token.token_value, NUM_IMM, lexval_manager ("0"));  // 분기 조건을 0과 비교, setcc
    Node * n5 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n8->token.token_value);   // condition이 false일 경우. (0과 eq) while에서 탈출한다.
    Node * n6 = tag_nt_instr_interpret_load(ast->brother, n2->token.token_value, n9->token.token_value);     // 본문 수행. temp_rA=continue_out, temp_rB=break_out
    Node * n7 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, n1->token.token_value);   // 본문 수행 완료. while 시작으로 이동한다.

    n1->brother = n2;
    n2->brother = n3;
    n3->brother = n4;
    n4->brother = n5;
    n5->brother = n6;
    n6->brother = n7;
    n7->brother = n8;
    n8->brother = n9;

    Node * n = node_maker(n1, NULL, TAG_LINE_SET, 0);

    return n;
}

Node * line_do(Node * ast, int temp_in_rA, int temp_in_rB) 
{
    Node * n1 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: do_start
    n1->token.token_value = n1->son->brother->token.token_value;
    Node * n3 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: continue_out
    n3->token.token_value = n3->son->brother->token.token_value;
    Node * n7 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: break_out
    n7->token.token_value = n7->son->brother->token.token_value;

    Node * n2 = tag_nt_instr_interpret_load(ast, n3->token.token_value, n7->token.token_value);     // 본문 수행. temp_rA=continue_out, temp_rB=break_out
    Node * n4 = tag_nt_instr_interpret_load(ast->brother, 0, 0);     // condition 수행
    Node * n5 = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n4->token.token_value, NUM_IMM, lexval_manager ("0"));  // 분기 조건을 0과 비교, setcc
    Node * n6 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_NE, TAG_LABEL, n1->token.token_value);   // condition이 true일 경우. (0과 ne) do 시작으로 이동한다.

    n1->brother = n2;
    n2->brother = n3;
    n3->brother = n4;
    n4->brother = n5;
    n5->brother = n6;
    n6->brother = n7;

    Node * n = node_maker(n1, NULL, TAG_LINE_SET, 0);

    return n;
}

Node * line_for(Node * ast, int temp_in_rA, int temp_in_rB) 
{
    Node * n2 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: for_start
    n2->token.token_value = n2->son->brother->token.token_value;
    Node * n6 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: continue_out
    n6->token.token_value = n6->son->brother->token.token_value;
    Node * n9 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: for_end
    n9->token.token_value = n9->son->brother->token.token_value;
    Node * n10 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: break_out
    n10->token.token_value = n10->son->brother->token.token_value;

    Node * n8 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, n2->token.token_value);   // for문 회차 수행 완료. for 시작으로 이동한다.
        //printf("\n\n\n\n\n\n CONTINUE LABEL IS: %d\n\n\n\n\n", n6->token.token_value);

    Node * n5 = tag_nt_instr_interpret_load(ast->brother->brother->brother, n6->token.token_value, n10->token.token_value);     // 본문 수행. temp_rA=continue_out, temp_rB=break_out

    n5->brother = n6;
    n8->brother = n9;
    n9->brother = n10;


    if (ast->brother->token.token_number != NT_FOR_EXP) {
        Node * n3 = tag_nt_instr_interpret_load(ast->brother, 0, 0);     // for 인자2 수행
        Node * n_cmp = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, n3->token.token_value, NUM_IMM, lexval_manager ("0"));  // 반복 조건을 0과 비교, setcc
        Node * n4 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, n9->token.token_value);   // condition이 false일 경우. (0과 eq) for 끝으로 이동한다.
        n2->brother = n3;
        n3->brother = n_cmp;
        n_cmp->brother = n4;
        n4->brother = n5;
    } else {
        n2->brother = n5;
    }

    if (ast->brother->brother->token.token_number != NT_FOR_EXP) {
        Node * n7 = tag_nt_instr_interpret_load(ast->brother->brother, 0, 0);     // for 인자3 수행
        n6->brother = n7;
        n7->brother = n8;
    } else {
        n6->brother = n8;
    }

    if (ast->son->token.token_number != PN_SEMI) {
        Node * n1 = tag_nt_instr_interpret_load(ast->son, 0, 0);     // for 인자1 수행
        n1->brother = n2;
        Node * n = node_maker(n1, NULL, TAG_LINE_SET, 0);
        return n;
    } else {
        Node * n = node_maker(n2, NULL, TAG_LINE_SET, 0);
        return n;
    }




}

Node * line_switch(Node * ast, int temp_in_rA, int temp_in_rB) 
{
    Switch_table * case_table = case_table_list[ast->token.token_value];
    Node * cond = tag_nt_instr_interpret_load(ast->son, 0, 0);    // condition 수행
    Node * n1_tail = node_maker(NULL, NULL, TAG_NOP, 0);
    Node * n1 = node_maker(cond, NULL, TAG_LINE_SET, 0);
    cond->brother = n1_tail;
    for (int i = 0; i < case_table->count; i++) {    // condition의 결과와 case들을 비교하는 반복문
        printf("DEBUG SWITCH CASE LOOP: I = %d, ast->token.token_value = %d\n\n\n", i, ast->token.token_value);

        if (case_table->cases[i]->is_default == 0) {
            Node * cmp = line_maker(TAG_CMP, TAG_TEMP, 0, TAG_TEMP, cond->token.token_value, NUM_IMM, case_table->cases[i]->name);
            Node * branch = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_EQ, TAG_LABEL, case_table->cases[i]->id);

            n1_tail->brother = cmp;
            cmp->brother = branch;
            n1_tail = branch;
        }
    }
    for (int i = 0; i < case_table->count; i++) {
        if (case_table->cases[i]->is_default == 1) {
            Node * branch = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, case_table->cases[i]->id);
            n1_tail->brother = branch;
            n1_tail = branch;
        }
    }

    printf("Switch Table Loading Finished.\n");

    Node * n4 = line_maker(TAG_LABEL_MAKE, TAG_LABEL, label_count++, TAG_TEMP, 0, TAG_TEMP, 0);   // label making: switch_end
    n4->token.token_value = n4->son->brother->token.token_value;
    Node * n2 = line_maker(TAG_BRANCH, TAG_TEMP, 0, TAG_COND, COND_AL, TAG_LABEL, n4->token.token_value);   // condition에 맞는 case가 하나도 없을 시, 본문을 수행하지 않고 switch 종료.
    Node * n3 = tag_nt_instr_interpret_load(ast->son->brother, temp_in_rA, n4->token.token_value);     // 본문 수행. temp_rA=continue_out, temp_rB=break_out

    n1->brother = n2;
    n2->brother = n3;
    n3->brother = n4;

    Node * n = node_maker(n1, NULL, TAG_LINE_SET, 0);

    return n;
}


Node * static_list() {
    Node * static_var_start = node_maker(NULL, NULL, TAG_LINE, 0);
    Node * static_var_current = static_var_start;

    for (int i = 1; i < symbol_id_count; i++) {
        Symbol_info * symbol = symbol_finder_from_symbol_id(i);
        if (symbol->init_option == 1 || symbol->init_option == 2) {
            if ((symbol->type_tree->token.token_number == TYPE_ARRAY || symbol->type_tree->token.token_number == KW_STRUCT) && symbol->init_val_list == NULL) {
                Node * empty_init = node_maker(NULL, NULL, NT_INIT, 0);
                symbol->init_val_list = static_init_type_checker(symbol->type_tree, empty_init);
                free(empty_init);
            }
            Node * static_var_node = node_maker(NULL, NULL, TAG_STATIC_VAR, symbol->id);
            Node * static_var_node_is_global = node_maker(NULL, NULL, TAG_TEMP, symbol->is_global);
            Node * static_var_node_init_val;
            if (symbol->type_tree->token.token_number == TYPE_ARRAY || symbol->type_tree->token.token_number == KW_STRUCT) {
                static_var_node_init_val = copy_tree(symbol->init_val_list);
            } else {
                static_var_node_init_val = node_maker(NULL, NULL, TAG_TEMP, symbol->init_value);
            }
            

            static_var_node->son = static_var_node_is_global;
            static_var_node_is_global->brother = static_var_node_init_val;

            static_var_current->brother = static_var_node;
            static_var_current = static_var_current->brother;
        }
    }

    Node * static_var_list = node_maker(static_var_start->brother, NULL, TAG_STATIC_LIST, 0);
    free(static_var_start);

    return static_var_list;
}

Node * global_list() {
    Node * static_var_start = node_maker(NULL, NULL, TAG_LINE, 0);
    Node * static_var_current = static_var_start;

    for (int i = 1; i < symbol_id_count; i++) {
        Symbol_info * symbol = symbol_finder_from_symbol_id(i);
        if ((symbol->is_global == 1) && (symbol->is_func == 1 || symbol->init_option == 1 || symbol->init_option == 2)) {
            Node * static_var_node = node_maker(NULL, NULL, TAG_GLOBAL, symbol->name);

            static_var_current->brother = static_var_node;
            static_var_current = static_var_current->brother;
        }
    }

    Node * static_var_list = node_maker(static_var_start->brother, NULL, TAG_GLOBAL_LIST, 0);
    free(static_var_start);

    return static_var_list;
}








/* *********************************************
************************************************
************************************************
***********                          ***********
***********    MAIN TAG GENERATOR    ***********
***********                          ***********
************************************************
************************************************
********************************************* */

Node * tag_generator(Node * parse_input, char * tagtree_name)
{
    temp_count = symbol_id_count + 1;
    label_count = label_id_count + 1;

    Node * tag_top;
    Node * tag_static_var;
    Node * tag_global_sym;

    temp_table = malloc(sizeof(Symbol_table));
    temp_table->limit = 4;
    temp_table->count = 0;
    temp_table->symbols = malloc(sizeof(Symbol_info*) * 4);


    FILE *taggenfp = fopen(tagtree_name, "w");         // 처리 결과 ast를 저장할 파일 오픈

    if (taggenfp == NULL) {           // 두 파일 중 하나라도 열지 못할 시 비정상 종료
        printf("TAG Generate 결과를 저장할 파일 읽기 실패. 시도한 파일명: %s\n", tagtree_name);
        exit(1);
    }


    tag_top = tag_nt_program(parse_input);
    tag_static_var = static_list();
    tag_global_sym = global_list();
    tag_static_var->brother = tag_top->son;
    tag_global_sym->brother = tag_static_var;
    tag_top->son = tag_global_sym;
    
    printf("심볼의 타입 KW_NOSIGN을 KW_SIGNEd로 변환.\n");
    for (int i = 1; i < symbol_id_count; i++) {
        Symbol_info * symbol = symbol_finder_from_symbol_id(i);
        if (symbol->type_tree->token.token_number == KW_NOSIGN) symbol->type_tree->token.token_number = KW_SIGNED;
    }

    bin_tree_printer(tag_top);
    bin_tree_file_printer(tag_top, taggenfp);

    printf("TAG Generating Finished.\n");
    fclose(taggenfp);
    return tag_top;
}