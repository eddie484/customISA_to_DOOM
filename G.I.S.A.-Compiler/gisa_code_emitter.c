#include "gisa_compiler.h"

int flat_limit;

char * lexval_finder (int table_num) {
    //printf("주소는: %p\n", (void *)lex_val_table);
    return lex_val_table[table_num].lexeme_name;
}


void asm_global_printer(Node * node, FILE * codeemitfp) {
    while (node != NULL) {
        char * global_name = lexval_finder(node->token.token_value);
        printf(".global %s\n", global_name);
        fprintf(codeemitfp, ".global %s\n", global_name);
        node = node->brother;
    }
}

void asm_static_printer(Node * node, FILE * codeemitfp) {
    while (node != NULL) {
        Node * content = node->son;
        int content_count = 0;
        while (content != NULL) {
            Symbol_info * symbol = symbol_finder_from_symbol_id(node->token.token_value);
            char * label_name = lexval_finder(symbol->name);
            int label_id = symbol->id;
            int content_size = content->son->token.token_value;
            int content_value;

            if (content->token.token_number == SEM_SYMBOL) {
                content_value = content->token.token_value;

                printf("\tMOVI R1 DATA_ID_%d\n", content->token.token_value);
                fprintf(codeemitfp, "\tMOVI R1 DATA_ID_%d\n", content->token.token_value);
            } else {
                content_value = atoi(lexval_finder(content->token.token_value));

                if ((content_value << 12 >> 12) == content_value) {
                    printf("\tMOVI R1 #%d\n", content_value);
                    fprintf(codeemitfp, "\tMOVI R1 #%d\n", content_value);
                } else {
                    printf("\tMOVH R1 #%d\n", ((content_value & 0xFFFF0000)) >> 16);
                    fprintf(codeemitfp, "\tMOVH R1 #%d\n", ((content_value & 0xFFFF0000)) >> 16);
                    printf("\tORI R1 R1 #%d\n", (content_value & 0x0000FFFF));
                    fprintf(codeemitfp, "\tORI R1 R1 #%d\n", (content_value & 0x0000FFFF));
                }
            }

            if (content_count == 0) {
                if (symbol->is_global == 1) {
                    printf(".data DATA_%s %d %d\n", label_name, content_size, content_value);
                    fprintf(codeemitfp, ".data DATA_%s %d %d\n", label_name, content_size, content_value);
                } else {
                    printf(".data DATA_ID_%d %d %d\n", label_id, content_size, content_value);
                    fprintf(codeemitfp, ".data DATA_ID_%d %d %d\n", label_id, content_size, content_value);
                }
            } else {
                if (symbol->is_global == 1) {
                    printf(".data - %d %d\n", content_size, content_value);
                    fprintf(codeemitfp, ".data - %d %d\n", content_size, content_value);
                } else {
                    printf(".data - %d %d\n", content_size, content_value);
                    fprintf(codeemitfp, ".data - %d %d\n", content_size, content_value);
                }
            }

            content_count++;
            content = content->brother;
        }
        
        
        node = node->brother;
    }
}

void asm_func_printer(Node * node, FILE * codeemitfp){
    //printf("<%d, %d>\n", node->token.token_number, node->token.token_value);
    
    switch (node->token.token_number) {            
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
                        printf("\n\tMOV R0 R%d\n", node->son->brother->brother->brother->token.token_value);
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
        asm_func_printer(node->son, codeemitfp);
    }
    
    if (node->brother != NULL) {
        asm_func_printer(node->brother, codeemitfp);
    }
}



void code_emitter(Node * codegen_result, char * asmoutput_name)
{
    FILE *codeemitfp = fopen(asmoutput_name, "w");         // 처리 결과 ast를 저장할 파일 오픈

    if (codeemitfp == NULL) {           // 두 파일 중 하나라도 열지 못할 시 비정상 종료
        printf("어셈블리 코드를 저장할 파일 읽기 실패. 시도한 파일명: %s\n", asmoutput_name);
        exit(1);
    }

    asm_global_printer(codegen_result->son->son, codeemitfp);
    asm_static_printer(codegen_result->son->brother->son, codeemitfp);
    if (codegen_result->son->brother->brother != NULL) asm_func_printer(codegen_result->son->brother->brother, codeemitfp);

    
    printf("Code Emitting Finished.\n");
    fclose(codeemitfp);
}