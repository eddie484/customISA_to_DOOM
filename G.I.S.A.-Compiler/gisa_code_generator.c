#include "gisa_compiler.h"


Node * static_array_listing(Node * cur_content, Node * symbol_member, Node * type_tree_member);
Node * static_struct_listing(Node * cur_content, Node * symbol_member, Str_mem_info * str_member);
Node * asm_pass1_terminal(Node * tag);
Node * asm_pass1_nt_program(Node * tag);
Node * asm_pass1_nt_static_list(Node * tag);
Node * asm_pass1_nt_function(Node * tag);
Node * asm_pass1_nt_param_receive(Node * tag);
Node * asm_pass1_nt_block(Node * tag);
Node * asm_pass1_nt_instr(Node * tag);
Node * asm_pass1_nt_instr_brother(Node * tag);
Node * asm_pass1_nt_instr_loop(Node * tag);
Node * asm_pass1_nt_return(Node * tag);

void asm_pass2_temp_to_stack(Node * node);
void asm_pass3_prologue_maker(Node * node);


int stack_location = 0;




/* ***********************************
**************************************
**************************************
***********                ***********
***********    PASS ONE    ***********
***********                ***********
**************************************
**************************************
*********************************** */

void temp_loc_alloc(Symbol_info * temp_symbol, char * str) {
    if (temp_symbol->location.location == 0) {    // 아직 위치 배정이 안 된 temp의 경우, stack_location을 증가시켜 위치를 배정한다.
        int temp_size = temp_symbol->size;
        /*int align_size = 
        int align_val = 4 - (stack_location % temp_size);
        stack_location += (temp_size + align_val);*/
        stack_location += temp_size;
        temp_symbol->location.location = stack_location;
        snprintf(str, 12, "%d", -stack_location);
    } else {    // 이미 위치 배정이 된 temp의 경우.
        snprintf(str, 12, "%d", -temp_symbol->location.location);
    }
}

Node * static_array_listing(Node * cur_content, Node * symbol_member, Node * type_tree_member) {

    while (symbol_member != NULL) {
        if (type_tree_member->token.token_number == TYPE_ARRAY) {
            cur_content = static_array_listing(cur_content, symbol_member->son, type_tree_member->son);
        } else if (type_tree_member->token.token_number == KW_STRUCT) {
            cur_content = static_struct_listing(cur_content, symbol_member->son, struct_finder_from_struct_id(type_tree_member->token.token_value)->members);
        } else {
            if (symbol_member->token.token_number == SEM_SYMBOL) {
                cur_content->brother = node_maker(NULL, NULL, SEM_SYMBOL, symbol_member->token.token_value);
            } else {
                cur_content->brother = node_maker(NULL, NULL, NUM_IMM, symbol_member->token.token_value);
            }
            cur_content = cur_content->brother;
            cur_content->son = node_maker(NULL, NULL, TYPE_BYTEWIDTH, type_tree_size(type_tree_member));
        }

        symbol_member = symbol_member->brother;
    }

    return cur_content;
}

Node * static_struct_listing(Node * cur_content, Node * symbol_member, Str_mem_info * str_member) {

    while (str_member != NULL) {
        if (str_member->type_tree->token.token_number == TYPE_ARRAY) {
            cur_content = static_array_listing(cur_content, symbol_member->son, str_member->type_tree->son);
        } else if (str_member->type_tree->token.token_number == KW_STRUCT) {
            cur_content = static_struct_listing(cur_content, symbol_member->son, struct_finder_from_struct_id(str_member->type_tree->token.token_value)->members);
        } else {
            if (symbol_member->token.token_number == SEM_SYMBOL) {
                cur_content->brother = node_maker(NULL, NULL, SEM_SYMBOL, symbol_member->token.token_value);
            } else {
                cur_content->brother = node_maker(NULL, NULL, NUM_IMM, symbol_member->token.token_value);
            }
            cur_content = cur_content->brother;
            cur_content->son = node_maker(NULL, NULL, TYPE_BYTEWIDTH, type_tree_size(str_member->type_tree));
        }

        symbol_member = symbol_member->brother;
        str_member = str_member->next_mem;
    }

    return cur_content;
}


Node * asm_pass1_terminal(Node * tag){
    if (tag->token.token_number >= IDENT && tag->token.token_number <= PN_SEMI) {
        printf("Processing: terminal <%d, %d>\n", tag->token.token_number, tag->token.token_value);
        Node * n = node_maker(NULL, NULL, tag->token.token_number, tag->token.token_value);

        return n;
    } else {
        printf("TAG to asm tree pass1 과정에서 오류 발생: terminal node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", tag->token.token_number);
        exit(1);
    }
}

Node * asm_pass1_nt_program(Node * tag){
    if (tag->token.token_number == TAG_PROGRAM) {
        printf("Processing: asm_pass1_nt_program\n");
        Node * global_list = copy_tree(tag->son->son);
        Node * x1 = node_maker(global_list, NULL, ASM_GLOBAL_LIST, 0);

        Node * static_list = asm_pass1_nt_static_list(tag->son->brother->son);
        Node * x2 = node_maker(static_list, NULL, ASM_STATIC_LIST, 0);
        Node * x3 = asm_pass1_nt_function(tag->son->brother->brother);
        Node * n = node_maker(x1, NULL, ASM_PROGRAM, 0);

        x1->brother = x2;
        x2->brother = x3;

        return n;
    } else {
        printf("TAG to asm tree pass1 과정에서 오류 발생: TAG_PROGRAM node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", tag->token.token_number);
        exit(1);
    }
}

Node * asm_pass1_nt_static_list(Node * tag){
    Node * cur_static_var = tag;
    Node * asm_static_var = node_maker(NULL, NULL, 0, 0);
    Node * cur_asm_static_var = asm_static_var;
    while (cur_static_var != NULL && cur_static_var->token.token_number == TAG_STATIC_VAR) {
        Symbol_info * symbol = symbol_finder_from_symbol_id(cur_static_var->token.token_value);
        cur_asm_static_var->brother = node_maker(NULL, NULL, ASM_STATIC_VAR, cur_static_var->token.token_value);
        Node * init_content = node_maker(NULL, NULL, 0, 0);
        Node * cur_content = init_content;

        if (symbol->type_tree->token.token_number == TYPE_ARRAY) {
            if (symbol->init_val_list == NULL) {    // 초기값이 없는 배열일 경우
                Node * empty_init = node_maker(NULL, NULL, NT_INIT, 0);
                symbol->init_val_list = static_init_type_checker(symbol->type_tree, empty_init);
                free(empty_init);
            }

            Node * symbol_member = symbol->init_val_list;
            static_array_listing(cur_content, symbol_member->son, symbol->type_tree->son);
            
            
        } else if (symbol->type_tree->token.token_number == KW_STRUCT) {
            if (symbol->init_val_list == NULL) {    // 초기값이 없는 구조체일 경우
                Node * empty_init = node_maker(NULL, NULL, NT_INIT, 0);
                symbol->init_val_list = static_init_type_checker(symbol->type_tree, empty_init);
                free(empty_init);
            }
                    
            Str_mem_info * str_member = struct_finder_from_struct_id(symbol->type_tree->token.token_value)->members;
            Node * symbol_member = symbol->init_val_list;
            if (symbol_member->token.token_number == NT_INIT) symbol_member = symbol_member->son;

            static_struct_listing(cur_content, symbol_member, str_member);
            
            
        } else {
            if (symbol->init_val_list != NULL && symbol->init_val_list->token.token_number == SEM_SYMBOL) {
                cur_content->brother = node_maker(NULL, NULL, SEM_SYMBOL, symbol->init_val_list->token.token_value);
            } else {
                int init_value;
                if (symbol->init_option == 1) {
                    init_value = symbol->init_value;
                } else {
                    init_value = lexval_manager("0");
                }
                cur_content->brother = node_maker(NULL, NULL, NUM_IMM, init_value);
            }
            cur_content->brother->son = node_maker(NULL, NULL, TYPE_BYTEWIDTH, symbol->size);
        }

        cur_asm_static_var->brother->son = init_content->brother;
        free(init_content);
        cur_asm_static_var = cur_asm_static_var->brother;
        cur_static_var = cur_static_var->brother;
    }

    Node * return_asm_static_var = asm_static_var->brother;
    free(asm_static_var);
    return return_asm_static_var;
}

Node * asm_pass1_nt_function(Node * tag){
    if (tag != NULL && tag->token.token_number == TAG_FUNCTION) {
        Node * brother_func = NULL;
        if (tag->brother != NULL && tag->brother->token.token_number == TAG_FUNCTION) {
            printf("Processing: brother function을 처리합니다.\n");
            brother_func = asm_pass1_nt_function(tag->brother);
        }
        
        printf("Processing: asm_pass1_nt_function\n");
        Node * x1 = asm_pass1_nt_param_receive(tag->son);
        Node * x2 = asm_pass1_nt_block(tag->son->brother);

        x1->brother = x2;

        Node * n = node_maker(x1, brother_func, ASM_FUNCTION, tag->token.token_value);

        return n;
    } else if (tag == NULL) {
        printf("TAG to asm tree pass1: 모든 함수 처리가 완료되었습니다.\n");
        return NULL;
    } else {
        printf("TAG to asm tree pass1 과정에서 오류 발생: NT_FUNCTION node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", tag->token.token_number);
        exit(1);
    }
}

Node * asm_pass1_nt_param_receive(Node * tag){
    // 인자들 값 가져오기 작업 할 곳!
    int param_count = 0;

    if (tag->son != NULL) {
        param_count++;
        Node * couning_current_param = tag->son->brother;
        while (couning_current_param != NULL) {
            param_count++;
            couning_current_param = couning_current_param->brother;
        }
    }


    Node * param_get_set = node_maker(NULL, NULL, ASM_LINE_SET, 0);
    Node * current_param_node = tag->son;
    if (param_count >= 1) {
        Node * param_1 = line_maker(ASM_MOV, TAG_TEMP, current_param_node->token.token_value, TAG_TEMP, 0, ASM_REGISTER, 4);
        param_get_set->son = param_1;
        current_param_node = current_param_node->brother;

        if (param_count >= 2) {
            Node * param_2 = line_maker(ASM_MOV, TAG_TEMP, current_param_node->token.token_value, TAG_TEMP, 0, ASM_REGISTER, 5);
            param_1->brother = param_2;
            current_param_node = current_param_node->brother;

            if (param_count >= 3) {
                Node * param_3 = line_maker(ASM_MOV, TAG_TEMP, current_param_node->token.token_value, TAG_TEMP, 0, ASM_REGISTER, 6);
                param_2->brother = param_3;
                current_param_node = current_param_node->brother;

                if (param_count >= 4) {
                    // 4개 이상 인자들 스택에서 뽑아오기 구현해야 함.

                    // 스택에 저장된 인자값 가져오기
                    Node * param_stack;

                    int n = (4 - 4) * 4;
                    char param_stack_size[12];
                    snprintf(param_stack_size, sizeof(param_stack_size), "%d", n);
                    param_stack = line_maker(ASM_LDR, TAG_TEMP, current_param_node->token.token_value, ASM_REGISTER, 13, NUM_IMM, lexval_manager (param_stack_size));
                    current_param_node = current_param_node->brother;

                    param_3->brother = param_stack;

                    printf("param_receive: param count %d\n\n\n", param_count);

                    for (int i = 5; i <= param_count; i++) {
                        n = (i - 4) * 4;
                        snprintf(param_stack_size, sizeof(param_stack_size), "%d", n);
                        param_stack->brother = line_maker(ASM_LDR, TAG_TEMP, current_param_node->token.token_value, ASM_REGISTER, 13, NUM_IMM, lexval_manager (param_stack_size));
                        current_param_node = current_param_node->brother;

                        param_stack = param_stack->brother;
                    }


                }
            }
        }
    }

    return param_get_set;
}

Node * asm_pass1_nt_func_call(Node * tag){
    // 인자들 값 저장하고 함수로 점프하는 작업 할 곳!
    int param_count = 0;
    Node * stack_space_making_for_param = NULL;
    Node * stack_space_return_for_param = NULL;

    if (tag->son != NULL) {
        param_count++;
        Node * couning_current_param = tag->son->brother;
        while (couning_current_param != NULL) {
            param_count++;
            couning_current_param = couning_current_param->brother;
        }
    }

    Node * param_set = node_maker(NULL, NULL, ASM_LINE_SET, 0);

    if (param_count >= 1) {
        Node * param_instr_1 = asm_pass1_nt_instr_loop(tag->son);
        Node * param_save_1 = line_maker(ASM_MOV, ASM_REGISTER, 4, TAG_TEMP, 0, TAG_TEMP, param_instr_1->token.token_value);
        param_set->son = param_instr_1;
        param_instr_1->brother = param_save_1;

        if (param_count >= 2) {
            Node * param_instr_2 = asm_pass1_nt_instr_loop(tag->son->brother);
            Node * param_save_2 = line_maker(ASM_MOV, ASM_REGISTER, 5, TAG_TEMP, 0, TAG_TEMP, param_instr_2->token.token_value);
            param_instr_1->brother = param_instr_2;
            param_instr_2->brother = param_save_1;
            param_save_1->brother = param_save_2;

            if (param_count >= 3) {
                Node * param_instr_3 = asm_pass1_nt_instr_loop(tag->son->brother->brother);
                Node * param_save_3 = line_maker(ASM_MOV, ASM_REGISTER, 6, TAG_TEMP, 0, TAG_TEMP, param_instr_3->token.token_value);
                param_instr_2->brother = param_instr_3;
                param_instr_3->brother = param_save_1;
                param_save_2->brother = param_save_3;

                if (param_count >= 4) {
                    // 4개 이상 인자들 스택에 넣기 구현해야 함.

                    // 저장할 인자만큼 스택 크기 늘리기
                    int n = -(((param_count - 3) * 4) + 7 & ~7);
                    char param_stack_size[12];
                    snprintf(param_stack_size, sizeof(param_stack_size), "%d", n);
                    stack_space_making_for_param = line_maker(ASM_ADD, ASM_REGISTER, 14, ASM_REGISTER, 14, NUM_IMM, lexval_manager (param_stack_size));
                    stack_space_return_for_param = line_maker(ASM_SUB, ASM_REGISTER, 14, ASM_REGISTER, 14, NUM_IMM, lexval_manager (param_stack_size));

                    // 인자들 실행시켜 temp에 인자값 가져오기
                    Node * param_instr_stack;
                    Node * param_save_stack;
                    Node * current_param = tag->son->brother->brother->brother;

                    param_instr_stack = asm_pass1_nt_instr_loop(current_param);
                    param_save_stack = line_maker(ASM_STR, TAG_TEMP, param_instr_stack->token.token_value, ASM_REGISTER, 14, NUM_IMM, lexval_manager ("0"));
                    param_instr_3->brother = param_instr_stack;
                    param_save_3->brother = param_save_stack;

                    current_param = current_param->brother;

                    for (int i = 5; i <= param_count; i++) {
                        param_instr_stack->brother = asm_pass1_nt_instr_loop(current_param);

                        n = (i - 4) * 4;
                        snprintf(param_stack_size, sizeof(param_stack_size), "%d", n);
                        param_save_stack->brother = line_maker(ASM_STR, TAG_TEMP, param_instr_stack->brother->token.token_value, ASM_REGISTER, 14, NUM_IMM, lexval_manager (param_stack_size));
                        current_param = current_param->brother;
                        param_save_stack = param_save_stack->brother;

                        param_instr_stack = param_instr_stack->brother;
                    }

                    param_instr_stack->brother = param_save_1;

                }

                
            }
        }
    }

    
    Node * func_calling = line_maker(ASM_JMPL, ASM_REGISTER, 15, TAG_TEMP, 0, TAG_LABEL, tag->token.token_value);
    Node * ret_val_saving;
    
    Node * n = NULL;

    if (tag->brother->token.token_value == 0) { // 리턴 temp id여야 할 value가 0이라는 것은, 리턴값을 저장하지 않는 함수, 즉 타입이 void인 함수임을 의미한다.
        if (param_count >= 4) {
            stack_space_making_for_param->brother = param_set;
            param_set->brother = func_calling;
            func_calling->brother = stack_space_return_for_param;

            n = node_maker(stack_space_making_for_param, NULL, ASM_LINE_SET, 0);
        } else {
            param_set->brother = func_calling;

            n = node_maker(param_set, NULL, ASM_LINE_SET, 0);
        }
    } else {
        ret_val_saving = line_maker(ASM_MOV, TAG_TEMP, tag->brother->token.token_value, TAG_TEMP, 0, ASM_REGISTER, 0);

        if (param_count >= 4) {
            stack_space_making_for_param->brother = param_set;
            param_set->brother = func_calling;
            func_calling->brother = ret_val_saving;
            ret_val_saving->brother = stack_space_return_for_param;

            n = node_maker(stack_space_making_for_param, NULL, ASM_LINE_SET, 0);
        } else {
            param_set->brother = func_calling;
            func_calling->brother = ret_val_saving;

            n = node_maker(param_set, NULL, ASM_LINE_SET, 0);
        }
    }

    

    return n;
}

Node * asm_pass1_nt_block(Node * tag){
    if (tag->token.token_number == TAG_BLOCK) {
        printf("Processing: asm_pass1_nt_block\n");
        if (tag->son != NULL) {
            Node * x1 = asm_pass1_nt_instr(tag->son);
            Node * n = node_maker(x1, NULL, ASM_BLOCK, 0);    // Node로 감싸지 않으면 brother로 묶여있던 ASM_INSTR이 끊기는 문제 발생.

            return n;
        } else {
            return NULL;
        }
        
    } else {
        printf("TAG to asm tree pass1 과정에서 오류 발생: TAG_BLOCK node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", tag->token.token_number);
        exit(1);
    }
}

Node * asm_pass1_nt_instr(Node * tag){
    if (tag->token.token_number == TAG_INSTR) {
        printf("Processing: asm_pass1_nt_instr\n");
        Node * x1 = NULL;
        if (tag->son != NULL) {
            x1 = asm_pass1_nt_instr_brother(tag->son);
        }
        
        Node * n = node_maker(x1, NULL, ASM_INSTR, 0);

        if (tag->brother != NULL) {
            Node * n1 = asm_pass1_nt_instr(tag->brother);
            n->brother = n1;
        }

        return n;
    } else if (tag->token.token_number == TAG_NOP) {
        if (tag->brother != NULL) {
            return asm_pass1_nt_instr(tag->brother);
        } else {
            return NULL;
        }
    } else {
        printf("TAG to asm tree pass1 과정에서 오류 발생: NT_CONTENT node를 처리해야 하지만, %d 노드가 입력되었습니다.\n", tag->token.token_number);
        exit(1);
    }
}

Node * asm_pass1_nt_instr_brother(Node * tag) {
    Node * n = NULL;

    if (tag->token.token_number != TAG_NOP) {
        n = asm_pass1_nt_instr_loop(tag);

        if (tag->token.token_number == TAG_FUNC_CALL) {
            tag = tag->brother;
        }
    } else {
        if (tag->brother != NULL) {
            return asm_pass1_nt_instr_brother(tag->brother);
        } else return NULL;
    }

    if (tag->brother != NULL) {
        Node * n1 = asm_pass1_nt_instr_brother(tag->brother);
        n->brother = n1;
    }

    return n;
}

Node * asm_pass1_nt_instr_loop(Node * tag){
    if (tag->token.token_number == TAG_NOP) {
        Node * n = node_maker(NULL, NULL, ASM_LINE_SET, tag->token.token_value);
        
        return n;
    } else if (tag->token.token_number == TAG_LINE_SET) {
        Node * x1 = asm_pass1_nt_instr_brother(tag->son);
        Node * n = node_maker(x1, NULL, ASM_LINE_SET, tag->token.token_value);
        
        return n;
    } else if (tag->token.token_number == TAG_LINE){
        if (tag->son->token.token_number == KW_RETURN){
            Node * n = line_maker(ASM_RET, TAG_TEMP, 0, TAG_TEMP, 0, TAG_TEMP, tag->son->brother->brother->brother->token.token_value);

            return n;
        } else if (tag->son->token.token_number == OP_NEG && tag->son->brother->brother->token.token_number == TAG_TEMP && tag->son->brother->brother->token.token_value == 0) {
            Node * n1 = line_maker(ASM_MOV, ASM_REGISTER, 2, TAG_TEMP, 0, NUM_IMM, lexval_manager ("0"));
            Node * n2 = line_maker(ASM_SUB, tag->son->brother->token.token_number, tag->son->brother->token.token_value, ASM_REGISTER, 2, tag->son->brother->brother->brother->token.token_number, tag->son->brother->brother->brother->token.token_value);

            n1->brother = n2;

            Node * n = node_maker(n1, NULL, ASM_LINE_SET, tag->token.token_value);

            return n;
        } else if (tag->son->token.token_number == TAG_SIGNEXT || tag->son->token.token_number == TAG_ZEROEXT || tag->son->token.token_number == TAG_BYTECUT) {
            Node * n1 = line_maker(ASM_MOV, tag->son->brother->token.token_number, tag->son->brother->token.token_value, TAG_TEMP, 0, tag->son->brother->brother->brother->token.token_number, tag->son->brother->brother->brother->token.token_value);    // 모든 연산을 메모리->레지스터->메모리 로 진행하는 현재 구조 상, 별도의 바이트 확장/절단 없이 str/ldr 조합으로 가능하고, 해당 부분은 중복처리 되므로, 해당 부분은 차후 레지스터 최적화 이후, 레지스터 비트확장/감소가 필요해질 경우 구현한다.

            Node * n = node_maker(n1, NULL, ASM_LINE_SET, tag->token.token_value);

            return n;
        } else if (tag->son->token.token_number == TAG_MOV) {
            int src_temp = tag->son->brother->brother->brother->token.token_value;
            int src_type = tag->son->brother->brother->brother->token.token_number;
            int dst_temp = tag->son->brother->token.token_value;
            int dst_type = tag->son->brother->token.token_number;
            Symbol_info * dst_symbol = symbol_finder_from_symbol_id(dst_temp);
            int dst_size = dst_symbol->size;
            int offset_size = 0;

            Node * n1;

            if (dst_symbol->type_tree->token.token_number != KW_STRUCT) {
                n1 = line_maker(ASM_MOV, dst_type, dst_temp, TAG_TEMP, 0, src_type, src_temp);
                n1->token.token_value = tag->token.token_value;
                
                return n1;
                
            } else {
                Node * n = node_maker(NULL, NULL, ASM_LINE_SET, tag->token.token_value);
                Node * cur_line = n;

                while (dst_size >= 4) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", offset_size);

                    Node * ldr_4 = line_maker(ASM_LDR, ASM_REGISTER, 1, TAG_TEMP_POINTER, src_temp, NUM_IMM, lexval_manager(offset));
                    ldr_4->token.token_value = ldr_4->son->brother->token.token_value;
                    Node * str_4 = line_maker(ASM_STR, ASM_REGISTER, 1, TAG_TEMP_POINTER, dst_temp, NUM_IMM, lexval_manager(offset));
                    str_4->token.token_value = str_4->son->brother->token.token_value;

                    dst_size -= 4;
                    offset_size += 4;

                    cur_line->brother = ldr_4;
                    ldr_4->brother = str_4;
                    cur_line = str_4;
                }

                while (dst_size >= 2) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", offset_size);

                    Node * ldr_2 = line_maker(ASM_LDRH, ASM_REGISTER, 1, TAG_TEMP_POINTER, src_temp, NUM_IMM, lexval_manager(offset));
                    ldr_2->token.token_value = ldr_2->son->brother->token.token_value;
                    Node * str_2 = line_maker(ASM_STRH, ASM_REGISTER, 1, TAG_TEMP_POINTER, dst_temp, NUM_IMM, lexval_manager(offset));
                    str_2->token.token_value = str_2->son->brother->token.token_value;

                    dst_size -= 2;
                    offset_size += 2;

                    cur_line->brother = ldr_2;
                    ldr_2->brother = str_2;
                    cur_line = str_2;
                }

                while (dst_size >= 1) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", offset_size);

                    Node * ldr_1 = line_maker(ASM_LDRB, ASM_REGISTER, 1, TAG_TEMP_POINTER, src_temp, NUM_IMM, lexval_manager(offset));
                    ldr_1->token.token_value = ldr_1->son->brother->token.token_value;
                    Node * str_1 = line_maker(ASM_STRB, ASM_REGISTER, 1, TAG_TEMP_POINTER, dst_temp, NUM_IMM, lexval_manager(offset));
                    str_1->token.token_value = str_1->son->brother->token.token_value;

                    dst_size -= 1;
                    offset_size += 1;

                    cur_line->brother = ldr_1;
                    ldr_1->brother = str_1;
                    cur_line = str_1;
                }

                n->son = n->brother;
                n->brother = NULL;

                return n;

                
            }


        
        } else if (tag->son->token.token_number == TAG_LOAD) {
            int src_val = tag->son->brother->brother->brother->token.token_value;
            int dst_val = tag->son->brother->token.token_value;
            int src_type = tag->son->brother->brother->brother->token.token_number;
            int dst_type = tag->son->brother->token.token_number;
            Symbol_info * dst_symbol = symbol_finder_from_symbol_id(dst_val);

            Node * n;
            if (dst_symbol->type_tree->token.token_number == KW_UNSIGNED || dst_symbol->type_tree->token.token_number == KW_POINTER) {
                if (dst_symbol->size == 4) {
                    n = line_maker(ASM_LDR, dst_type, dst_val, src_type, src_val, NUM_IMM, lexval_manager ("0"));
                } else if (dst_symbol->size == 2) {
                    n = line_maker(ASM_LDRH, dst_type, dst_val, src_type, src_val, NUM_IMM, lexval_manager ("0"));
                } else if (dst_symbol->size == 1) {
                    n = line_maker(ASM_LDRB, dst_type, dst_val, src_type, src_val, NUM_IMM, lexval_manager ("0"));
                }
            } else if (dst_symbol->type_tree->token.token_number == KW_SIGNED) {
                if (dst_symbol->size == 4) {
                    n = line_maker(ASM_LDR, dst_type, dst_val, src_type, src_val, NUM_IMM, lexval_manager ("0"));
                } else if (dst_symbol->size == 2) {
                    n = line_maker(ASM_LDRSH, dst_type, dst_val, src_type, src_val, NUM_IMM, lexval_manager ("0"));
                } else if (dst_symbol->size == 1) {
                    n = line_maker(ASM_LDRSB, dst_type, dst_val, src_type, src_val, NUM_IMM, lexval_manager ("0"));
                }
            } else if (dst_symbol->type_tree->token.token_number == KW_STRUCT) {
                int dst_size = dst_symbol->size;
                int offset_size = 0;
                
                n = node_maker(NULL, NULL, ASM_LINE_SET, tag->token.token_value);
                //Node * ptr_ldr = line_maker(ASM_LDR, ASM_REGISTER, 3, src_type, src_val, NUM_IMM, lexval_manager("0"));
                
                //n->son = ptr_ldr;
                //Node * cur_line = ptr_ldr;
                Node * cur_line = n;

                while (dst_size >= 4) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", offset_size);

                    Node * ldr_4 = line_maker(ASM_LDR, ASM_REGISTER, 1, src_type, src_val, NUM_IMM, lexval_manager(offset));  // src_type: TAG_TEMP
                    ldr_4->token.token_value = ldr_4->son->brother->token.token_value;
                    Node * str_4 = line_maker(ASM_STR, ASM_REGISTER, 1, TAG_TEMP_POINTER, dst_val, NUM_IMM, lexval_manager(offset));
                    str_4->token.token_value = str_4->son->brother->token.token_value;

                    dst_size -= 4;
                    offset_size += 4;

                    cur_line->brother = ldr_4;
                    ldr_4->brother = str_4;
                    cur_line = str_4;
                }

                while (dst_size >= 2) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", offset_size);

                    Node * ldr_2 = line_maker(ASM_LDRH, ASM_REGISTER, 1, src_type, src_val, NUM_IMM, lexval_manager(offset));
                    ldr_2->token.token_value = ldr_2->son->brother->token.token_value;
                    Node * str_2 = line_maker(ASM_STRH, ASM_REGISTER, 1, TAG_TEMP_POINTER, dst_val, NUM_IMM, lexval_manager(offset));
                    str_2->token.token_value = str_2->son->brother->token.token_value;

                    dst_size -= 2;
                    offset_size += 2;

                    cur_line->brother = ldr_2;
                    ldr_2->brother = str_2;
                    cur_line = str_2;
                }

                while (dst_size >= 1) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", offset_size);

                    Node * ldr_1 = line_maker(ASM_LDRB, ASM_REGISTER, 1, src_type, src_val, NUM_IMM, lexval_manager(offset));
                    ldr_1->token.token_value = ldr_1->son->brother->token.token_value;
                    Node * str_1 = line_maker(ASM_STRB, ASM_REGISTER, 1, TAG_TEMP_POINTER, dst_val, NUM_IMM, lexval_manager(offset));
                    str_1->token.token_value = str_1->son->brother->token.token_value;

                    dst_size -= 1;
                    offset_size += 1;

                    cur_line->brother = ldr_1;
                    ldr_1->brother = str_1;
                    cur_line = str_1;
                }

                n->son = n->brother;
                n->brother = NULL;
                
            }
            n->token.token_value = tag->token.token_value;

            return n;
        } else if (tag->son->token.token_number == TAG_STORE) {
            int dst_val = tag->son->brother->token.token_value;
            int src_val = tag->son->brother->brother->brother->token.token_value;
            int dst_type = tag->son->brother->token.token_number;
            int src_type = tag->son->brother->brother->brother->token.token_number;
            Symbol_info * src_symbol = symbol_finder_from_symbol_id(src_val);

            Node * n;
            if (src_symbol->type_tree->token.token_number != KW_STRUCT) {
                if (src_symbol->size == 4) {
                    n = line_maker(ASM_STR, src_type, src_val, dst_type, dst_val, NUM_IMM, lexval_manager ("0"));
                } else if (src_symbol->size == 2) {
                    n = line_maker(ASM_STRH, src_type, src_val, dst_type, dst_val, NUM_IMM, lexval_manager ("0"));
                } else if (src_symbol->size == 1) {
                    n = line_maker(ASM_STRB, src_type, src_val, dst_type, dst_val, NUM_IMM, lexval_manager ("0"));
                }
            } else if (src_symbol->type_tree->token.token_number == KW_STRUCT) {
                int src_size = src_symbol->size;
                int offset_size = 0;
                
                n = node_maker(NULL, NULL, ASM_LINE_SET, tag->token.token_value);
                Node * cur_line = n;

                while (src_size >= 4) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", offset_size);

                    Node * ldr_4 = line_maker(ASM_LDR, ASM_REGISTER, 1, TAG_TEMP_POINTER, src_val, NUM_IMM, lexval_manager(offset));  // dst_type: TAG_TEMP
                    ldr_4->token.token_value = ldr_4->son->brother->token.token_value;
                    Node * str_4 = line_maker(ASM_STR, ASM_REGISTER, 1, dst_type, dst_val, NUM_IMM, lexval_manager(offset));
                    str_4->token.token_value = str_4->son->brother->token.token_value;

                    src_size -= 4;
                    offset_size += 4;

                    cur_line->brother = ldr_4;
                    ldr_4->brother = str_4;
                    cur_line = str_4;
                }

                while (src_size >= 2) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", offset_size);

                    Node * ldr_2 = line_maker(ASM_LDRH, ASM_REGISTER, 1, TAG_TEMP_POINTER, src_val, NUM_IMM, lexval_manager(offset));
                    ldr_2->token.token_value = ldr_2->son->brother->token.token_value;
                    Node * str_2 = line_maker(ASM_STRH, ASM_REGISTER, 1, dst_type, dst_val, NUM_IMM, lexval_manager(offset));
                    str_2->token.token_value = str_2->son->brother->token.token_value;

                    src_size -= 2;
                    offset_size += 2;

                    cur_line->brother = ldr_2;
                    ldr_2->brother = str_2;
                    cur_line = str_2;
                }

                while (src_size >= 1) {
                    char offset[12];
                    snprintf(offset, sizeof(offset), "%d", offset_size);

                    Node * ldr_1 = line_maker(ASM_LDRB, ASM_REGISTER, 1, TAG_TEMP_POINTER, src_val, NUM_IMM, lexval_manager(offset));
                    ldr_1->token.token_value = ldr_1->son->brother->token.token_value;
                    Node * str_1 = line_maker(ASM_STRB, ASM_REGISTER, 1, dst_type, dst_val, NUM_IMM, lexval_manager(offset));
                    str_1->token.token_value = str_1->son->brother->token.token_value;

                    src_size -= 1;
                    offset_size += 1;

                    cur_line->brother = ldr_1;
                    ldr_1->brother = str_1;
                    cur_line = str_1;
                }

                n->son = n->brother;
                n->brother = NULL;
                
            }
            n->token.token_value = tag->token.token_value;            

            return n;
        } else if (tag->son->token.token_number == TAG_LOAD_WITH_OFFSET) {
            int src_base_temp = tag->son->brother->brother->token.token_value;
            int src_base_type = tag->son->brother->brother->token.token_number;
            
            int offset_lexval = tag->son->brother->brother->brother->token.token_value;

            int dst_temp = tag->son->brother->token.token_value;
            int dst_type = tag->son->brother->token.token_number;
            Symbol_info * dst_symbol = symbol_finder_from_symbol_id(dst_temp);
            int dst_size = dst_symbol->size;
            
            Node * n;
            if (dst_symbol->type_tree->token.token_number == KW_UNSIGNED || dst_symbol->type_tree->token.token_number == KW_POINTER) {
                if (dst_size == 4) {
                    n = line_maker(ASM_LDR, dst_type, dst_temp, src_base_type, src_base_temp, NUM_IMM, offset_lexval);
                } else if (dst_size == 2) {
                    n = line_maker(ASM_LDRH, dst_type, dst_temp, src_base_type, src_base_temp, NUM_IMM, offset_lexval);
                } else if (dst_size == 1) {
                    n = line_maker(ASM_LDRB, dst_type, dst_temp, src_base_type, src_base_temp, NUM_IMM, offset_lexval);
                }
            } else if (dst_symbol->type_tree->token.token_number == KW_SIGNED) {
                if (dst_size == 4) {
                    n = line_maker(ASM_LDR, dst_type, dst_temp, src_base_type, src_base_temp, NUM_IMM, offset_lexval);
                } else if (dst_size == 2) {
                    n = line_maker(ASM_LDRSH, dst_type, dst_temp, src_base_type, src_base_temp, NUM_IMM, offset_lexval);
                } else if (dst_size == 1) {
                    n = line_maker(ASM_LDRSB, dst_type, dst_temp, src_base_type, src_base_temp, NUM_IMM, offset_lexval);
                }
            } else if (dst_symbol->type_tree->token.token_number == KW_STRUCT) {
                int offset_size = 0;
                int src_struct_offset = atoi(lexval_finder(offset_lexval));
                
                n = node_maker(NULL, NULL, ASM_LINE_SET, tag->token.token_value);
                Node * cur_line = n;

                while (dst_size >= 4) {
                    char offset_src[12];
                    snprintf(offset_src, sizeof(offset_src), "%d", offset_size + src_struct_offset);
                    char offset_dst[12];
                    snprintf(offset_dst, sizeof(offset_dst), "%d", offset_size);

                    Node * ldr_4 = line_maker(ASM_LDR, ASM_REGISTER, 1, src_base_type, src_base_temp, NUM_IMM, lexval_manager(offset_src));
                    ldr_4->token.token_value = ldr_4->son->brother->token.token_value;
                    Node * str_4 = line_maker(ASM_STR, ASM_REGISTER, 1, TAG_TEMP_POINTER, dst_temp, NUM_IMM, lexval_manager(offset_dst));
                    str_4->token.token_value = str_4->son->brother->token.token_value;

                    dst_size -= 4;
                    offset_size += 4;

                    cur_line->brother = ldr_4;
                    ldr_4->brother = str_4;
                    cur_line = str_4;
                }

                while (dst_size >= 2) {
                    char offset_src[12];
                    snprintf(offset_src, sizeof(offset_src), "%d", offset_size + src_struct_offset);
                    char offset_dst[12];
                    snprintf(offset_dst, sizeof(offset_dst), "%d", offset_size);

                    Node * ldr_2 = line_maker(ASM_LDRH, ASM_REGISTER, 1, src_base_type, src_base_temp, NUM_IMM, lexval_manager(offset_src));
                    ldr_2->token.token_value = ldr_2->son->brother->token.token_value;
                    Node * str_2 = line_maker(ASM_STRH, ASM_REGISTER, 1, TAG_TEMP_POINTER, dst_temp, NUM_IMM, lexval_manager(offset_dst));
                    str_2->token.token_value = str_2->son->brother->token.token_value;

                    dst_size -= 2;
                    offset_size += 2;

                    cur_line->brother = ldr_2;
                    ldr_2->brother = str_2;
                    cur_line = str_2;
                }

                while (dst_size >= 1) {
                    char offset_src[12];
                    snprintf(offset_src, sizeof(offset_src), "%d", offset_size + src_struct_offset);
                    char offset_dst[12];
                    snprintf(offset_dst, sizeof(offset_dst), "%d", offset_size);

                    Node * ldr_1 = line_maker(ASM_LDRB, ASM_REGISTER, 1, src_base_type, src_base_temp, NUM_IMM, lexval_manager(offset_src));
                    ldr_1->token.token_value = ldr_1->son->brother->token.token_value;
                    Node * str_1 = line_maker(ASM_STRB, ASM_REGISTER, 1, TAG_TEMP_POINTER, dst_temp, NUM_IMM, lexval_manager(offset_dst));
                    str_1->token.token_value = str_1->son->brother->token.token_value;

                    dst_size -= 1;
                    offset_size += 1;

                    cur_line->brother = ldr_1;
                    ldr_1->brother = str_1;
                    cur_line = str_1;
                }

                n->son = n->brother;
                n->brother = NULL;
                
            }
            n->token.token_value = tag->token.token_value;

            return n;
            
        } else if (tag->son->token.token_number == TAG_STORE_WITH_OFFSET) {
            int src_temp = tag->son->brother->brother->token.token_value;
            int src_type = tag->son->brother->brother->token.token_number;
            Symbol_info * src_symbol = symbol_finder_from_symbol_id(src_temp);
            int src_size = src_symbol->size;
            
            int offset_lexval = tag->son->brother->brother->brother->token.token_value;

            int dst_base_temp = tag->son->brother->token.token_value;
            int dst_base_type = tag->son->brother->token.token_number;
            

            Node * n;
            if (src_symbol->type_tree->token.token_number != KW_STRUCT) {
                if (src_size == 4) {
                    n = line_maker(ASM_STR, src_type, src_temp, dst_base_type, dst_base_temp, NUM_IMM, offset_lexval);
                } else if (src_size == 2) {
                    n = line_maker(ASM_STRH, src_type, src_temp, dst_base_type, dst_base_temp, NUM_IMM, offset_lexval);
                } else if (src_size == 1) {
                    n = line_maker(ASM_STRB, src_type, src_temp, dst_base_type, dst_base_temp, NUM_IMM, offset_lexval);
                }
            } else if (src_symbol->type_tree->token.token_number == KW_STRUCT) {
                int offset_size = 0;
                int dst_struct_offset = atoi(lexval_finder(offset_lexval));
                
                n = node_maker(NULL, NULL, ASM_LINE_SET, tag->token.token_value);
                Node * cur_line = n;

                while (src_size >= 4) {
                    char offset_src[12];
                    snprintf(offset_src, sizeof(offset_src), "%d", offset_size);
                    char offset_dst[12];
                    snprintf(offset_dst, sizeof(offset_dst), "%d", offset_size + dst_struct_offset);

                    Node * ldr_4 = line_maker(ASM_LDR, ASM_REGISTER, 1, TAG_TEMP_POINTER, src_temp, NUM_IMM, lexval_manager(offset_src));  // dst_type: TAG_TEMP
                    ldr_4->token.token_value = ldr_4->son->brother->token.token_value;
                    Node * str_4 = line_maker(ASM_STR, ASM_REGISTER, 1, dst_base_type, dst_base_temp, NUM_IMM, lexval_manager(offset_dst));
                    str_4->token.token_value = str_4->son->brother->token.token_value;

                    src_size -= 4;
                    offset_size += 4;

                    cur_line->brother = ldr_4;
                    ldr_4->brother = str_4;
                    cur_line = str_4;
                }

                while (src_size >= 2) {
                    char offset_src[12];
                    snprintf(offset_src, sizeof(offset_src), "%d", offset_size);
                    char offset_dst[12];
                    snprintf(offset_dst, sizeof(offset_dst), "%d", offset_size + dst_struct_offset);

                    Node * ldr_2 = line_maker(ASM_LDRH, ASM_REGISTER, 1, TAG_TEMP_POINTER, src_temp, NUM_IMM, lexval_manager(offset_src));
                    ldr_2->token.token_value = ldr_2->son->brother->token.token_value;
                    Node * str_2 = line_maker(ASM_STRH, ASM_REGISTER, 1, dst_base_type, dst_base_temp, NUM_IMM, lexval_manager(offset_dst));
                    str_2->token.token_value = str_2->son->brother->token.token_value;

                    src_size -= 2;
                    offset_size += 2;

                    cur_line->brother = ldr_2;
                    ldr_2->brother = str_2;
                    cur_line = str_2;
                }

                while (src_size >= 1) {
                    char offset_src[12];
                    snprintf(offset_src, sizeof(offset_src), "%d", offset_size);
                    char offset_dst[12];
                    snprintf(offset_dst, sizeof(offset_dst), "%d", offset_size + dst_struct_offset);

                    Node * ldr_1 = line_maker(ASM_LDRB, ASM_REGISTER, 1, TAG_TEMP_POINTER, src_temp, NUM_IMM, lexval_manager(offset_src));
                    ldr_1->token.token_value = ldr_1->son->brother->token.token_value;
                    Node * str_1 = line_maker(ASM_STRB, ASM_REGISTER, 1, dst_base_type, dst_base_temp, NUM_IMM, lexval_manager(offset_dst));
                    str_1->token.token_value = str_1->son->brother->token.token_value;

                    src_size -= 1;
                    offset_size += 1;

                    cur_line->brother = ldr_1;
                    ldr_1->brother = str_1;
                    cur_line = str_1;
                }

                n->son = n->brother;
                n->brother = NULL;
                
            }
            n->token.token_value = tag->token.token_value;

            return n;
            
        } else {
            Node * x4 = node_maker(NULL, NULL, tag->son->brother->brother->brother->token.token_number, tag->son->brother->brother->brother->token.token_value);
            Node * x3 = node_maker(NULL, x4, tag->son->brother->brother->token.token_number, tag->son->brother->brother->token.token_value);
            Node * x2 = node_maker(NULL, x3, tag->son->brother->token.token_number, tag->son->brother->token.token_value);
            Node * x1 = malloc(sizeof(Node));
            Node * n = node_maker(x1, NULL, ASM_LINE, tag->token.token_value);
            
            x1->son = NULL;
            x1->brother = x2;

            switch (tag->son->token.token_number) {
                case OP_TILDE:
                    x1->token.token_number = ASM_NOT;
                    break;
                    
                case OP_ADD:
                    x1->token.token_number = ASM_ADD;
                    break;
                    
                case OP_SUB:
                    x1->token.token_number = ASM_SUB;
                    break;
                    
                case OP_MUL:
                    x1->token.token_number = ASM_MUL;
                    break;
                    
                case OP_DIV:
                    if (symbol_finder_from_symbol_id(tag->son->brother->brother->token.token_value)->type_tree->token.token_number == KW_UNSIGNED) {
                        x1->token.token_number = ASM_DIVU;
                    } else if (symbol_finder_from_symbol_id(tag->son->brother->brother->token.token_value)->type_tree->token.token_number == KW_SIGNED) {
                        x1->token.token_number = ASM_DIV;
                    }                    
                    break;
                    
                case OP_MOD:
                    if (symbol_finder_from_symbol_id(tag->son->brother->brother->token.token_value)->type_tree->token.token_number == KW_UNSIGNED) {
                        x1->token.token_number = ASM_MODU;
                    } else if (symbol_finder_from_symbol_id(tag->son->brother->brother->token.token_value)->type_tree->token.token_number == KW_SIGNED) {
                        x1->token.token_number = ASM_MOD;
                    }
                    break;
                    
                case OP_AND:
                    x1->token.token_number = ASM_AND;
                    break;
                    
                case OP_OR:
                    x1->token.token_number = ASM_OR;
                    break;
                    
                case OP_XOR:
                    x1->token.token_number = ASM_XOR;
                    break;
                    
                case OP_SHL:
                    x1->token.token_number = ASM_SHL;
                    break;
                    
                case OP_ASR:
                    x1->token.token_number = ASM_ASR;
                    break;
                    
                case OP_LSR:
                    x1->token.token_number = ASM_LSR;
                    break;
                    
                case TAG_CMP:
                    x1->token.token_number = ASM_CMP;
                    break;
                    
                case TAG_LABEL_MAKE:
                    x1->token.token_number = ASM_LABEL;
                    break;
                    
                case TAG_BRANCH:
                    x1->token.token_number = ASM_B;
                    break;
                    
                case TAG_GET_ADDR:
                    x1->token.token_number = ASM_MOV;
                    break;
                    
                default:
                    x1->token = tag->son->token;
                    break;
            }
            x1->token.token_value = 0;

            return n;
        }
    } else if (tag->token.token_number == TAG_BLOCK) {
        Node * n = asm_pass1_nt_block(tag);

        return n;
    } else if (tag->token.token_number == TAG_FUNC_CALL) {
        Node * n = asm_pass1_nt_func_call(tag);
        return n;
    } else if (tag->token.token_number == TAG_PARAM_LIST) {
        printf("DEBUG: 확인필요. TAG_PARAM_LIST가 호출됨!!!!\n\n");
        return NULL;    // 재귀 방식 문제로 인해 잘못 호출되는 것임. 원래는 시작라벨의 brother로, instr_loop에서 호출되면 안됨. 중간5의 문제와 같은 원인.
    } else {
        printf("instr loop 중 잘못된 태그 토큰을 받았습니다: <%d, %d>\n", tag->token.token_number, tag->token.token_value);
        exit(1);
    }
}




/* ***********************************
**************************************
**************************************
***********                ***********
***********    PASS TWO    ***********
***********                ***********
**************************************
**************************************
*********************************** */

Node * load_temp_to_reg(int temp_val, int reg_num) {
    Symbol_info * temp_symbol = symbol_finder_from_symbol_id(temp_val);
    Node * original_line_node;
    if ((temp_val < temp_count && temp_val >= 1) && (temp_symbol->init_option != 0)) {
        if (temp_symbol->type_tree->token.token_number == KW_UNSIGNED || temp_symbol->type_tree->token.token_number == KW_POINTER) {
            if (temp_symbol->size == 4) {
                original_line_node = line_maker(ASM_LDR, ASM_REGISTER, reg_num, ASM_DATA_AREA, 0, NUM_IMM, temp_val);
            } else if (temp_symbol->size == 2) {
                original_line_node = line_maker(ASM_LDRH, ASM_REGISTER, reg_num, ASM_DATA_AREA, 0, NUM_IMM, temp_val);
            } else if (temp_symbol->size == 1) {
                original_line_node = line_maker(ASM_LDRB, ASM_REGISTER, reg_num, ASM_DATA_AREA, 0, NUM_IMM, temp_val);
            }
        } else if (temp_symbol->type_tree->token.token_number == KW_SIGNED) {
            if (temp_symbol->size == 4) {
                original_line_node = line_maker(ASM_LDR, ASM_REGISTER, reg_num, ASM_DATA_AREA, 0, NUM_IMM, temp_val);
            } else if (temp_symbol->size == 2) {
                original_line_node = line_maker(ASM_LDRSH, ASM_REGISTER, reg_num, ASM_DATA_AREA, 0, NUM_IMM, temp_val);
            } else if (temp_symbol->size == 1) {
                original_line_node = line_maker(ASM_LDRSB, ASM_REGISTER, reg_num, ASM_DATA_AREA, 0, NUM_IMM, temp_val);
            }
        }
                    
                    
    } else {
        char str[12];
        temp_loc_alloc(temp_symbol, str);

        if (temp_symbol->type_tree->token.token_number == KW_UNSIGNED || temp_symbol->type_tree->token.token_number == KW_POINTER) {
            if (temp_symbol->size == 4) {
                original_line_node = line_maker(ASM_LDR, ASM_REGISTER, reg_num, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));
            } else if (temp_symbol->size == 2) {
                original_line_node = line_maker(ASM_LDRH, ASM_REGISTER, reg_num, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));
            } else if (temp_symbol->size == 1) {
                original_line_node = line_maker(ASM_LDRB, ASM_REGISTER, reg_num, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));
            }
        } else if (temp_symbol->type_tree->token.token_number == KW_SIGNED) {
            if (temp_symbol->size == 4) {
                original_line_node = line_maker(ASM_LDR, ASM_REGISTER, reg_num, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));
            } else if (temp_symbol->size == 2) {
                original_line_node = line_maker(ASM_LDRSH, ASM_REGISTER, reg_num, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));
            } else if (temp_symbol->size == 1) {
                original_line_node = line_maker(ASM_LDRSB, ASM_REGISTER, reg_num, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));
            }
        }
                    
                    
    }

    return original_line_node;
}

Node * read_temp_pointer(int temp_val, int reg_num) {
    Symbol_info * temp_symbol = symbol_finder_from_symbol_id(temp_val);
    Node * original_line_node;
    if ((temp_val < temp_count && temp_val >= 1) && (temp_symbol->init_option != 0)) {
        original_line_node = line_maker(ASM_MOV, ASM_REGISTER, reg_num, TAG_TEMP, 0, ASM_DATA_AREA, temp_val);
                    
    } else {
        char str[12];
        temp_loc_alloc(temp_symbol, str);
        original_line_node = line_maker(ASM_ADD, ASM_REGISTER, reg_num, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));

    }

    return original_line_node;
}

void temp_to_reg_node_connector(Node * start_node, Node * original_line_node, int reg_num) {
    Node * son = original_line_node->son;

    original_line_node->son = start_node->son;
    original_line_node->brother = start_node->brother;
    original_line_node->token.token_number = start_node->token.token_number;
    original_line_node->token.token_value = start_node->token.token_value;

    start_node->son = son;
    start_node->brother = original_line_node;
    start_node->token.token_number = ASM_LINE;
    start_node->token.token_value = 0;

    Node * reg_node = original_line_node->son;
    for (int i = 0; i < reg_num; i++) {
        reg_node = reg_node->brother;
    }
    reg_node->token.token_number = ASM_REGISTER;
    reg_node->token.token_value = reg_num;
}


void asm_pass2_temp_to_stack(Node * node) {
    if (node->son != NULL) {
        asm_pass2_temp_to_stack(node->son);
    }
    
    if (node->brother != NULL) {
        asm_pass2_temp_to_stack(node->brother);
    }

    if (node->token.token_number == ASM_LINE) {
        Node * node_for_rA = node;

        // rD가 임시 레지스터일 경우
        if (node->son->brother->token.token_number == TAG_TEMP && node->son->brother->token.token_value != 0) { // rD
            int temp_val = node->son->brother->token.token_value;
            if (node->son->token.token_number == ASM_STR || node->son->token.token_number == ASM_STRB || node->son->token.token_number == ASM_STRH) {   // rD가 값을 불러오는 역할을 하는 경우

                Node * original_line_node = load_temp_to_reg(temp_val, 1);
                
                temp_to_reg_node_connector(node, original_line_node, 1);

                node_for_rA = original_line_node;
            } else {   // rD가 값을 저장하는 역할을 하는 경우
                
                Symbol_info * temp_symbol = symbol_finder_from_symbol_id(temp_val);
                Node * store_rD;
                if ((temp_val < temp_count && temp_val >= 1) && (temp_symbol->init_option != 0)) {
                    if (temp_symbol->size == 4) {
                        store_rD = line_maker(ASM_STR, ASM_REGISTER, 1, ASM_DATA_AREA, 0, NUM_IMM, temp_val);
                    } else if (temp_symbol->size == 2) {
                        store_rD = line_maker(ASM_STRH, ASM_REGISTER, 1, ASM_DATA_AREA, 0, NUM_IMM, temp_val);
                    } else if (temp_symbol->size == 1) {
                        store_rD = line_maker(ASM_STRB, ASM_REGISTER, 1, ASM_DATA_AREA, 0, NUM_IMM, temp_val);
                    }
                    
                } else {
                    char str[12];
                    temp_loc_alloc(temp_symbol, str);

                    if (temp_symbol->size == 4) {
                        store_rD = line_maker(ASM_STR, ASM_REGISTER, 1, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));
                    } else if (temp_symbol->size == 2) {
                        store_rD = line_maker(ASM_STRH, ASM_REGISTER, 1, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));
                    } else if (temp_symbol->size == 1) {
                        store_rD = line_maker(ASM_STRB, ASM_REGISTER, 1, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str));
                    }
                    
                }
                store_rD->brother = node->brother;

                node->son->brother->token.token_number = ASM_REGISTER;
                node->son->brother->token.token_value = 1;
                node->brother = store_rD;
            }
            
        }

        Node * node_for_rB = node_for_rA;

        // rA가 임시변수일 경우
        if (node_for_rA->son->brother->brother->token.token_number == TAG_TEMP && node_for_rA->son->brother->brother->token.token_value != 0) { // rA
            int temp_val = node_for_rA->son->brother->brother->token.token_value;

            Node * original_line_node = load_temp_to_reg(temp_val, 2);

            temp_to_reg_node_connector(node_for_rA, original_line_node, 2);

            node_for_rB = original_line_node;

        // rA가 임시변수 포인터일 경우
        } else if (node_for_rA->son->brother->brother->token.token_number == TAG_TEMP_POINTER && node_for_rA->son->brother->brother->token.token_value != 0) { // rA
            int temp_val = node_for_rA->son->brother->brother->token.token_value;

            Node * original_line_node = read_temp_pointer(temp_val, 2);

            temp_to_reg_node_connector(node_for_rA, original_line_node, 2);

            node_for_rB = original_line_node;
        }

        // rB가 임시변수일 경우
        if (node_for_rB->son->brother->brother->brother->token.token_number == TAG_TEMP && node_for_rB->son->brother->brother->brother->token.token_value != 0) { // rB
            int temp_val = node_for_rB->son->brother->brother->brother->token.token_value;

            Node * original_line_node = load_temp_to_reg(temp_val, 3);
            
            temp_to_reg_node_connector(node_for_rB, original_line_node, 3);

        // rB가 임시변수 포인터일 경우
        } else if (node_for_rB->son->brother->brother->brother->token.token_number == TAG_TEMP_POINTER && node_for_rB->son->brother->brother->brother->token.token_value != 0) { // rB
            int temp_val = node_for_rB->son->brother->brother->brother->token.token_value;

            Node * original_line_node = read_temp_pointer(temp_val, 3);
            
            temp_to_reg_node_connector(node_for_rB, original_line_node, 3);
        }
    }
}




/* *************************************
****************************************
****************************************
***********                  ***********
***********    PASS THREE    ***********
***********                  ***********
****************************************
****************************************
************************************* */

void asm_pass3_prologue_maker(Node * node) {
    if (node->son != NULL) {
        asm_pass3_prologue_maker(node->son);
    }
    
    if (node->brother != NULL) {
        asm_pass3_prologue_maker(node->brother);
    }

    if (node->token.token_number == ASM_FUNCTION) {
        // STR R15 R14 -(stack_location + 4)
        int n = -(stack_location + 4);
        char str_r15[12];
        snprintf(str_r15, sizeof(str_r15), "%d", n);
        Node * p1 = line_maker(ASM_STR, ASM_REGISTER, 15, ASM_REGISTER, 14, NUM_IMM, lexval_manager (str_r15));

        // STR R13 R14 -(stack_location + 8)
        n = -(stack_location + 8);
        char str_r13[12];
        snprintf(str_r13, sizeof(str_r13), "%d", n);
        Node * p2 = line_maker(ASM_STR, ASM_REGISTER, 13, ASM_REGISTER, 14, NUM_IMM, lexval_manager (str_r13));

        // MOV R13 R14
        Node * p3 = line_maker(ASM_MOV, ASM_REGISTER, 13, TAG_TEMP, 0, ASM_REGISTER, 14);

        // ADD R14 R13 -(stack_location + 8)
        n = -((stack_location + 8) + 7 & ~7);
        snprintf(str_r13, sizeof(str_r13), "%d", n);
        Node * p4 = line_maker(ASM_ADD, ASM_REGISTER, 14, ASM_REGISTER, 13, NUM_IMM, lexval_manager (str_r13));
        

        p1->brother = p2;
        p2->brother = p3;
        p3->brother = p4;
        
        Node * prologue = node_maker(p1, node->son, ASM_PROLOGUE, 0);
        node->son = prologue;
    }

}




Node * code_generator(Node * parse_input, char * codegentree_name)
{
    Node * asm_pass1_top;
    Node * asm_pass2_top;
    Node * asm_pass3_top;


    FILE *codegenfp = fopen(codegentree_name, "w");         // 처리 결과 tag를 저장할 파일 오픈

    if (codegenfp == NULL) {           // 두 파일 중 하나라도 열지 못할 시 비정상 종료
        printf("Parse 결과를 저장할 파일 읽기 실패. 시도한 파일명: %s\n", codegentree_name);
        exit(1);
    }


    asm_pass1_top = asm_pass1_nt_program(parse_input);
    bin_tree_printer(asm_pass1_top);

    printf("Code Generating Pass 1 Finished.\n");

    if (asm_pass1_top->son->brother->brother != NULL) {
        asm_pass2_temp_to_stack(asm_pass1_top->son->brother->brother);
        bin_tree_printer(asm_pass1_top);

        printf("Code Generating Pass 2 Finished.\n");

        asm_pass3_prologue_maker(asm_pass1_top->son->brother->brother);
        bin_tree_printer(asm_pass1_top);

        printf("Code Generating Pass 3 Finished.\n");
    } else {
        printf("함수가 없는 프로그램입니다. Codegen Pass 2, 3은 동작하지 않습니다.\n");
    }
    
    

    bin_tree_file_printer(asm_pass1_top, codegenfp);

    printf("Code Generating Finished.\n");
    fclose(codegenfp);
    return asm_pass1_top;
}