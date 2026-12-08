#include "gisa_compiler.h"

int flat_limit;

char * lexval_finder (int table_num) {
    //printf("주소는: %p\n", (void *)lex_val_table);
    return lex_val_table[table_num].lexeme_name;
}

int array_counter(Node * type) {
    int count = 0;
    if (type->token.token_number == TYPE_ARRAY) count += atoi(lexval_finder(type->token.token_value));
    else return 1;
    
    if (type->son != NULL) count *= array_counter(type->son);
    if (type->brother != NULL) count *= array_counter(type->brother);

    return count;
}

int array_flatter(Node * arr, int * flatten, int * type, int count) {
    if (arr->token.token_number != NT_INIT) {
        if (arr->token.token_number == SEM_SYMBOL) {
            flatten[count] = arr->token.token_value; // 배열의 내용물이 심볼인 경우. 심볼 id를 배열 값으로 사용한다.
        }
        else {
            flatten[count] = atoi(lexval_finder(arr->token.token_value));    // 배열의 내용물이 정수값인 경우. lexeme value를 찾아 배열 값으로 사용한다.
        }

        type[count++] = arr->token.token_number;
    }

    if (arr->son != NULL) count = array_flatter(arr->son, flatten, type, count);
    if (arr->brother != NULL) count = array_flatter(arr->brother, flatten, type, count);

    return count;
}


void asm_printer(Node * node, FILE * codeemitfp){
    //printf("<%d, %d>\n", node->token.token_number, node->token.token_value);
    
    switch (node->token.token_number) {
        case ASM_PROGRAM:
            break;
            
        case TAG_GLOBAL: {
            char * global_name = lexval_finder(node->token.token_value);
            printf(".global %s\n", global_name);
            fprintf(codeemitfp, ".global %s\n", global_name);
            break;
        }
            
        case TAG_STATIC_VAR: {
            Symbol_info * symbol = symbol_finder_from_symbol_id(node->token.token_value);
            char * label_name = lexval_finder(symbol->name);
            int label_id = symbol->id;

            if (symbol->type_tree->token.token_number == TYPE_ARRAY) {
                flat_limit = array_counter(symbol->type_tree);

                int * flat_array = malloc(sizeof(int) * flat_limit);
                int * flat_array_type = malloc(sizeof(int) * flat_limit);   // token_number를 기록.
                array_flatter(symbol->init_val_list, flat_array, flat_array_type, 0);

                for (int i = 0; i < flat_limit; i++) {
                    if (symbol->init_val_list != NULL && flat_array_type[i] == SEM_SYMBOL) {
                        printf("\tMOVI R1 DATA_ID_%d\n", flat_array[i]);
                        fprintf(codeemitfp, "\tMOVI R1 DATA_ID_%d\n", flat_array[i]);
                    } else {
                        if ((flat_array[i] << 12 >> 12) == flat_array[i]) {
                            printf("\tMOVI R1 #%d\n", flat_array[i]);
                            fprintf(codeemitfp, "\tMOVI R1 #%d\n", flat_array[i]);
                        } else {
                            printf("\tMOVH R1 #%d\n", ((flat_array[i] & 0xFFFF0000)) >> 16);
                            fprintf(codeemitfp, "\tMOVH R1 #%d\n", ((flat_array[i] & 0xFFFF0000)) >> 16);
                            printf("\tORI R1 R1 #%d\n", (flat_array[i] & 0x0000FFFF));
                            fprintf(codeemitfp, "\tORI R1 R1 #%d\n", (flat_array[i] & 0x0000FFFF));
                        }
                    }
                    

                    if (i == 0) {
                        if (symbol->is_global == 1) {
                            printf(".data DATA_%s %d %d\n", label_name, symbol->size / flat_limit, flat_array[i]);
                            fprintf(codeemitfp, ".data DATA_%s %d %d\n", label_name, symbol->size / flat_limit, flat_array[i]);
                        } else {
                            printf(".data DATA_ID_%d %d %d\n", label_id, symbol->size / flat_limit, flat_array[i]);
                            fprintf(codeemitfp, ".data DATA_ID_%d %d %d\n", label_id, symbol->size / flat_limit, flat_array[i]);
                        }
                    } else {
                        if (symbol->is_global == 1) {
                            printf(".data - %d %d\n", symbol->size / flat_limit, flat_array[i]);
                            fprintf(codeemitfp, ".data - %d %d\n", symbol->size / flat_limit, flat_array[i]);
                        } else {
                            printf(".data - %d %d\n", symbol->size / flat_limit, flat_array[i]);
                            fprintf(codeemitfp, ".data - %d %d\n", symbol->size / flat_limit, flat_array[i]);
                        }
                    }
                }

                free(flat_array);
                free(flat_array_type);
            } else {
                int init_value;
                if (symbol->init_option == 1) {
                    init_value = atoi(lexval_finder(symbol->init_value));
                } else {
                    init_value = 0;
                }

                if (symbol->init_val_list != NULL && symbol->init_val_list->token.token_number == SEM_SYMBOL) {
                    printf("\tMOVI R1 DATA_ID_%d\n", symbol->init_val_list->token.token_value);
                    fprintf(codeemitfp, "\tMOVI R1 DATA_ID_%d\n", symbol->init_val_list->token.token_value);
                } else {
                    if ((init_value << 12 >> 12) == init_value) {
                        printf("\tMOVI R1 #%d\n", init_value);
                        fprintf(codeemitfp, "\tMOVI R1 #%d\n", init_value);
                    } else {
                        printf("\tMOVH R1 #%d\n", ((init_value & 0xFFFF0000)) >> 16);
                        fprintf(codeemitfp, "\tMOVH R1 #%d\n", ((init_value & 0xFFFF0000)) >> 16);
                        printf("\tORI R1 R1 #%d\n", (init_value & 0x0000FFFF));
                        fprintf(codeemitfp, "\tORI R1 R1 #%d\n", (init_value & 0x0000FFFF));
                    }
                }

                if (symbol->is_global == 1) {  
                    printf(".data DATA_%s %d %d\n", label_name, symbol->size, init_value);  // 여기의 마지막 인자 value는 사용되지 않음. 가독성을 위해 프린팅하는 것.
                    fprintf(codeemitfp, ".data DATA_%s %d %d\n", label_name, symbol->size, init_value); // 실제 value는 현재 R1에 있는 값을 이용한다.
                } else {
                    printf(".data DATA_ID_%d %d %d\n", label_id, symbol->size, init_value);
                    fprintf(codeemitfp, ".data DATA_ID_%d %d %d\n", label_id, symbol->size, init_value);
                }
            }
            
            break;
        }
            
        case ASM_FUNCTION: {
            char * label_name = lexval_finder(node->token.token_value);
            printf("\n%s:\n", label_name);
            fprintf(codeemitfp, "\n%s:\n", label_name);
            break;
        }
            
        case ASM_LINE: {
            switch(node->son->token.token_number) {
                case ASM_MOV: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_DATA_AREA) {
                        if (symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->is_global == 1) {
                            printf("\tMOVI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                            fprintf(codeemitfp, "\tMOVI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                        } else {
                            printf("\tMOVI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tMOVI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        } 
                    } else if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tMOV R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tMOV R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        if ((atoi(int_value) << 12 >> 12) == atoi(int_value)) { // 즉시값이 20비트 이하일 경우, movi로 저장한다.
                            printf("\tMOVI R%d #%s\n", node->son->brother->token.token_value, int_value);
                            fprintf(codeemitfp, "\tMOVI R%d #%s\n", node->son->brother->token.token_value, int_value);
                        } else { // 즉시값이 20비트 초과일 경우, movh와 ori의 조합으로 저장한다.
                            printf("\tMOVH R%d #%d\n", node->son->brother->token.token_value, ((atoi(int_value) & 0xFFFF0000)) >> 16);
                            fprintf(codeemitfp, "\tMOVH R%d #%d\n", node->son->brother->token.token_value, ((atoi(int_value) & 0xFFFF0000)) >> 16);
                            printf("\tORI R%d R%d #%d\n", node->son->brother->token.token_value, node->son->brother->token.token_value, (atoi(int_value) & 0x0000FFFF));
                            fprintf(codeemitfp, "\tORI R%d R%d #%d\n", node->son->brother->token.token_value, node->son->brother->token.token_value, (atoi(int_value) & 0x0000FFFF));
                        }
                        

                    } else {
                        printf("MOV의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_ADD: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tADD R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tADD R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tADDI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tADDI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("ADD의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_SUB: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tSUB R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tSUB R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tSUBI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tSUBI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("SUB의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_CMP: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tCMPS R%d R%d\n", node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tCMPS R%d R%d\n", node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tCMPIS R%d #%s\n", node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tCMPIS R%d #%s\n", node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("CMP의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_MUL: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tMUL R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tMUL R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tMULI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tMULI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("MUL의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_DIV: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tDIV R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tDIV R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tDIVI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tDIVI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("DIV의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_DIVU: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tDIVU R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tDIVU R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tDIVUI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tDIVUI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("DIVU의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_MOD: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tMOD R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tMOD R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tMODI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tMODI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("MOD의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_MODU: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tMODU R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tMODU R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tMODUI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tMODUI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("MODU의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }


                case ASM_AND: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tAND R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tAND R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tANDI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tANDI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("AND의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_OR: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tOR R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tOR R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tORI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tORI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("OR의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }


                case ASM_XOR: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tXOR R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tXOR R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tXORI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tXORI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("XOR의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }


                case ASM_SHL: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tSHL R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tSHL R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tSHLI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tSHLI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("SHL의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }


                case ASM_ASR: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tASR R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tASR R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tASRI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tASRI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("ASR의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }


                case ASM_LSR: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tLSR R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tLSR R%d R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tLSRI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tLSRI R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);

                    } else {
                        printf("LSR의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }


                case ASM_NOT: {
                    if (node->son->brother->brother->brother->token.token_number == ASM_REGISTER) {
                        printf("\tNOT R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tNOT R%d R%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);

                    } else if (node->son->brother->brother->brother->token.token_number == NUM_IMM) {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tNOTI R%d #%s\n", node->son->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tNOTI R%d #%s\n", node->son->brother->token.token_value, int_value);

                    } else {
                        printf("NOT의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_LDR: {
                    if (1) {
                        if (node->son->brother->brother->token.token_number == ASM_DATA_AREA) {
                            if (symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->is_global == 1) {
                                printf("\tLDRI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                                fprintf(codeemitfp, "\tLDRI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                            } else {
                                printf("\tLDRI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                                fprintf(codeemitfp, "\tLDRI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                            }
                            
                        } else {
                            char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                            printf("\tLDR R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                            fprintf(codeemitfp, "\tLDR R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        }
                        
                    } else {
                        printf("LDR의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_LDRH: {
                    if (1) {
                        if (node->son->brother->brother->token.token_number == ASM_DATA_AREA) {
                            if (symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->is_global == 1) {
                                printf("\tLDRHI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                                fprintf(codeemitfp, "\tLDRHI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                            } else {
                                printf("\tLDRHI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                                fprintf(codeemitfp, "\tLDRHI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                            }
                            
                        } else {
                            char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                            printf("\tLDRH R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                            fprintf(codeemitfp, "\tLDRH R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        }
                        
                    } else {
                        printf("LDRH의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_LDRSH: {
                    if (1) {
                        if (node->son->brother->brother->token.token_number == ASM_DATA_AREA) {
                            if (symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->is_global == 1) {
                                printf("\tLDRSHI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                                fprintf(codeemitfp, "\tLDRSHI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                            } else {
                                printf("\tLDRSHI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                                fprintf(codeemitfp, "\tLDRSHI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                            }
                            
                        } else {
                            char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                            printf("\tLDRSH R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                            fprintf(codeemitfp, "\tLDRSH R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        }
                        
                    } else {
                        printf("LDRSH의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_LDRB: {
                    if (1) {
                        if (node->son->brother->brother->token.token_number == ASM_DATA_AREA) {
                            if (symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->is_global == 1) {
                                printf("\tLDRBI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                                fprintf(codeemitfp, "\tLDRBI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                            } else {
                                printf("\tLDRBI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                                fprintf(codeemitfp, "\tLDRBI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                            }
                            
                        } else {
                            char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                            printf("\tLDRB R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                            fprintf(codeemitfp, "\tLDRB R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        }
                        
                    } else {
                        printf("LDRB의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_LDRSB: {
                    if (1) {
                        if (node->son->brother->brother->token.token_number == ASM_DATA_AREA) {
                            if (symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->is_global == 1) {
                                printf("\tLDRSBI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                                fprintf(codeemitfp, "\tLDRSBI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                            } else {
                                printf("\tLDRSBI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                                fprintf(codeemitfp, "\tLDRSBI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                            }
                            
                        } else {
                            char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                            printf("\tLDRSB R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                            fprintf(codeemitfp, "\tLDRSB R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        }
                        
                    } else {
                        printf("LDRSB의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_STR: {
                    if (1) {
                        if (node->son->brother->brother->token.token_number == ASM_DATA_AREA) {
                            if (symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->is_global == 1) {
                                printf("\tSTRI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                                fprintf(codeemitfp, "\tSTRI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                            } else {
                                printf("\tSTRI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                                fprintf(codeemitfp, "\tSTRI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                            }
                        } else {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tSTR R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tSTR R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        }
                        
                    } else {
                        printf("STR의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_STRH: {
                    if (1) {
                        if (node->son->brother->brother->token.token_number == ASM_DATA_AREA) {
                            if (symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->is_global == 1) {
                                printf("\tSTRHI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                                fprintf(codeemitfp, "\tSTRHI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                            } else {
                                printf("\tSTRHI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                                fprintf(codeemitfp, "\tSTRHI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                            }
                        } else {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tSTRH R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tSTRH R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        }
                        
                    } else {
                        printf("STRH의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_STRB: {
                    if (1) {
                        if (node->son->brother->brother->token.token_number == ASM_DATA_AREA) {
                            if (symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->is_global == 1) {
                                printf("\tSTRBI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                                fprintf(codeemitfp, "\tSTRBI R%d DATA_%s\n", node->son->brother->token.token_value, lexval_finder(symbol_finder_from_symbol_id(node->son->brother->brother->brother->token.token_value)->name));
                            } else {
                                printf("\tSTRBI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                                fprintf(codeemitfp, "\tSTRBI R%d DATA_ID_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                            }
                        } else {
                        char * int_value = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tSTRB R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        fprintf(codeemitfp, "\tSTRB R%d R%d #%s\n", node->son->brother->token.token_value, node->son->brother->brother->token.token_value, int_value);
                        }
                        
                    } else {
                        printf("STRB의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_B: {
                    switch (node->son->brother->brother->token.token_value) {
                        case (COND_EQ):
                            printf("\tBEQ LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBEQ LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;
                            
                        case (COND_NE):
                            printf("\tBNE LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBNE LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;
                            
                        case (COND_CS):
                            printf("\tBCS LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBCS LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;
                            
                        case (COND_CC):
                            printf("\tBCC LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBCC LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_MI):
                            printf("\tBMI LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBMI LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_PL):
                            printf("\tBPL LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBPL LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_VS):
                            printf("\tBVS LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBVS LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_VC):
                            printf("\tBVC LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBVC LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_HI):
                            printf("\tBHI LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBHI LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_LS):
                            printf("\tBLS LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBLS LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_GE):
                            printf("\tBGE LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBGE LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_LT):
                            printf("\tBLT LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBLT LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_GT):
                            printf("\tBGT LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBGT LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_LE):
                            printf("\tBLE LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBLE LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        case (COND_AL):
                            printf("\tBAL LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            fprintf(codeemitfp, "\tBAL LABEL_%d\n", node->son->brother->brother->brother->token.token_value);
                            break;

                        default:
                            printf("Condition Code Error! input cond: <%d, %d>\n", node->son->brother->brother->token.token_number, node->son->brother->brother->token.token_value);
                    }
                    break;
                }

                case ASM_JMPL: {
                    if (node->son->brother->token.token_value == 15) {
                        char * label_name = lexval_finder(node->son->brother->brother->brother->token.token_value);
                        printf("\tJMPL R%d %s\n", node->son->brother->token.token_value, label_name);
                        fprintf(codeemitfp, "\tJMPL R%d %s\n", node->son->brother->token.token_value, label_name);

                    } else {
                        printf("\tJMPL R%d LABEL_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tJMPL R%d LABEL_%d\n", node->son->brother->token.token_value, node->son->brother->brother->brother->token.token_value);
                    }
                    
                    break;
                }

                case ASM_LABEL: {
                    printf("LABEL_%d:\n", node->son->brother->token.token_value);
                    fprintf(codeemitfp, "LABEL_%d:\n", node->son->brother->token.token_value);
                    break;
                }

                case ASM_RET: {
                    if (1) {
                        printf("\tMOV R0 R%d\n", node->son->brother->brother->brother->token.token_value);
                        fprintf(codeemitfp, "\tMOV R0 R%d\n", node->son->brother->brother->brother->token.token_value);

                        printf("\tMOV R14 R13\n");
                        fprintf(codeemitfp, "\tMOV R14 R13\n");
                        
                        printf("\tLDR R13 R14 #%d\n", -(stack_location + 8));
                        fprintf(codeemitfp, "\tLDR R13 R14 #%d\n", -(stack_location + 8));
                        
                        printf("\tLDR R15 R14 #%d\n", -(stack_location + 4));
                        fprintf(codeemitfp, "\tLDR R15 R14 #%d\n", -(stack_location + 4));

                        printf("\tJMP R15\n");
                        fprintf(codeemitfp, "\tJMP R15\n");

                    } else {
                        printf("STR의 인자로 잘못된 형식이 입력되었습니다: <%d, %d>", node->son->brother->brother->brother->token.token_number, node->son->brother->brother->brother->token.token_value);
                    }
                    break;
                }

                default: {
                    printf("정의되지 않은 명령어가 입력되었습니다: <%d, %d>\n", node->son->token.token_number, node->son->token.token_value);
                    exit(1);
                }
            }
        }
            
    }


    if (node->son != NULL) {
        asm_printer(node->son, codeemitfp);
    }
    
    if (node->brother != NULL) {
        asm_printer(node->brother, codeemitfp);
    }
}



void code_emitter(Node * codegen_result, char * asmoutput_name)
{
    FILE *codeemitfp = fopen(asmoutput_name, "w");         // 처리 결과 ast를 저장할 파일 오픈

    if (codeemitfp == NULL) {           // 두 파일 중 하나라도 열지 못할 시 비정상 종료
        printf("어셈블리 코드를 저장할 파일 읽기 실패. 시도한 파일명: %s\n", asmoutput_name);
        exit(1);
    }


    asm_printer(codegen_result, codeemitfp);

    
    printf("Code Emitting Finished.\n");
    fclose(codeemitfp);
}