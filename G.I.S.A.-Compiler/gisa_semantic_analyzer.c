#include "gisa_compiler.h"

#define SYMBOL_TABLE_STACK_TOP  (symbol_table_stack[symbol_table_stack_count - 1])
#define STRUCT_TABLE_STACK_TOP  (struct_table_stack[struct_table_stack_count - 1])


int case_calculator (Node * node);
Node * get_type_tree_from_var_declr(Node * declr_node, Node * ident_node);
Node * get_type_tree_from_param_var_declr(Node * declr_node, Node * ident_node);
Node * get_type_tree_from_func_declr(Node * declr_node, Node * ident_node);
Node * get_type_tree_from_func_call(Node * ident_node);
int value_cut_typesize(int input, Node * typetree);
Node * static_init_type_checker(Node * type, Node * init_tree);
Node * string_to_init(char * string);
Symbol_info * string_to_symbol(char * string);
int is_number(Node * type);
void array_size_validate(Node * node);





/* *********************************************
************************************************
************************************************
***********                          ***********
***********    STRUCT TABLE STACK    ***********
***********                          ***********
************************************************
************************************************
********************************************* */

int struct_id_count = 1;

Struct_table ** struct_table_stack; // 사용중인 구조체테이블
int struct_table_stack_limit;
int struct_table_stack_count;

Struct_table ** struct_table_list;  // pop된 구조체테이블
int struct_table_list_limit;
int struct_table_list_count;




void push_struct() {
    printf("Pushing Start. Current Table stack count: %d\n", struct_table_stack_count);
    Struct_table * table = malloc(sizeof(Struct_table));
    table->limit = 8;
    table->count = 0;
    table->structs = malloc(sizeof(Struct_info *) * 8);

    struct_table_stack[struct_table_stack_count++] = table;
    
    if (struct_table_stack_count == struct_table_stack_limit) {
        struct_table_stack_limit = struct_table_stack_limit * 2;
        struct_table_stack = realloc(struct_table_stack, sizeof(Struct_table*) * struct_table_stack_limit);
    }

    printf("Pushing Finish. Current Table stack count: %d\n", struct_table_stack_count);
}

void pop_struct() {
    printf("Popping\n");
    struct_table_list[struct_table_list_count++] = struct_table_stack[--struct_table_stack_count];
    struct_table_stack[struct_table_stack_count] = NULL;

    
    if (struct_table_list_count == struct_table_list_limit) {
        struct_table_list_limit *= 2;
        struct_table_list = realloc(struct_table_list, sizeof(Struct_table*) * struct_table_list_limit);
    }
    
    if ((struct_table_stack_count <= struct_table_stack_limit / 4) && (struct_table_stack_count > 0)) {
        struct_table_stack_limit /= 2;
        struct_table_stack = realloc(struct_table_stack, sizeof(Struct_table*) * struct_table_stack_limit);
    }
}

int struct_add(Struct_info * struct_in, Struct_table * table) {
    table->structs[table->count++] = struct_in;
    
    if (table->count == table->limit) {
        table->limit *= 2;
        table->structs = realloc(table->structs, sizeof(Struct_info*) * table->limit);
    }

    return table->structs[table->count - 1]->id;
}


Struct_info * struct_finder_from_struct_name(int struct_name) {
    printf("DEBUG: NAME이 %d인 심볼을 찾기 위해 심볼 테이블 리스트를 순회합니다.\n", struct_name);
    for (int i = struct_table_stack_count - 1; i >= 0; i--) {      // 테이블 스택 순회
        Struct_table * table = struct_table_stack[i];

        for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
            Struct_info * struct_in = table->structs[j];

            if (struct_in == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                printf("DEBUG: struct_table_stack[%d][%d] is NULL\n", i, j);
                break;
            } else if (struct_name == struct_in->name) {
                printf("DEBUG: Struct NAME %d는 struct_table_list[%d][%d]에 정상적으로 선언된 심볼입니다.\n", struct_name, i, j);
                return struct_in;
            }

            printf("DEBUG: struct_table_stack[%d][%d]'s name is %d\n", i, j, struct_in->name);
        }
    }
    printf("오류: 선언되지 않은 Struct NAME %d을 사용하려 합니다. 종료합니다.\n", struct_name);
    exit(1);    // 미선언 변수 사용 시도한 경우.
}

Struct_info * struct_finder_from_struct_id(int struct_id) {
    if (struct_id <= struct_id_count) {
        printf("DEBUG: id가 명시변수 심볼 id 범위인 1~%d에 속하므로, 명시변수들 사이에서 심볼을 찾습니다.\n", struct_id_count);
        printf("DEBUG: id가 %d인 심볼을 찾기 위해 심볼 테이블 리스트를 순회합니다.\n", struct_id);
        for (int i = struct_table_list_count - 1; i >= 0; i--) {      // 테이블 스택 순회
            Struct_table * table = struct_table_list[i];

            for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
                Struct_info * struct_in = table->structs[j];

                if (struct_in == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                    printf("DEBUG: struct_table_list[%d][%d] is NULL\n", i, j);
                    break;
                } else if (struct_id == struct_in->id) {
                    printf("DEBUG: Struct ID %d는 struct_table_list[%d][%d]에 정상적으로 선언된 심볼입니다.\n", struct_id, i, j);
                    
                    return struct_in;
                }

                printf("DEBUG: struct_table_list[%d][%d]'s name is %d\n", i, j, struct_in->name);
            }
        }
    }

    printf("DEBUG: ID가 %d인 심볼을 찾기 위해 심볼 테이블 리스트를 순회합니다.\n", struct_id);
    for (int i = struct_table_stack_count - 1; i >= 0; i--) {      // 테이블 스택 순회
        Struct_table * table = struct_table_stack[i];

        for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
            Struct_info * struct_in = table->structs[j];

            if (struct_in == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                printf("DEBUG: struct_table_stack[%d][%d] is NULL\n", i, j);
                break;
            } else if (struct_id == struct_in->id) {
                printf("DEBUG: Struct ID %d는 struct_table_list[%d][%d]에 정상적으로 선언된 심볼입니다.\n", struct_id, i, j);
                return struct_in;
            }

            printf("DEBUG: struct_table_stack[%d][%d]'s id is %d\n", i, j, struct_in->id);
        }
    }
    printf("오류: 선언되지 않은 Struct ID %d을 사용하려 합니다. 종료합니다.\n", struct_id);
    exit(1);    // 미선언 변수 사용 시도한 경우.
}

Str_mem_info * member_finder_from_struct_using_member_name(Struct_info * str, int member_name) {
    Str_mem_info * member = str->members;

    while (member != NULL) {
        if (member->name == member_name) {
            printf("구조체는 이름이 %s 인 멤버를 가지고 있습니다. 멤버를 리턴합니다.\n", lexval_finder(member_name));
            return member;
        }

        member = member->next_mem;
    }

    printf("오류: 구조체가 가지고 있지 않은 멤버 이름 %s을 사용하려 합니다. 종료합니다.\n", lexval_finder(member_name));
    exit(1);
}


int struct_maker(Node * node) {
    // 현재 테이블에 이미 같은 이름의 구조체가 있는지 순회해 검토. 있다면 오류 발생.
    Struct_table * top_table = STRUCT_TABLE_STACK_TOP;
    for (int j = 0; j <= top_table->count - 1; j++) {        // 테이블 내부 순회
        Struct_info * str = top_table->structs[j];
        printf("DEBUG. j: %d\n", j);
        if (str == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
            printf("DEBUG. Table[%d] is NULL. Break.\n", j);
            break;
        } else if (node->son->token.token_value == str->name) {
            printf("이전에 선언한 Struct Name <%d, %d>을 재선언하고 있습니다. 구조체의 id %d를 리턴합니다.\n", node->son->token.token_number, node->son->token.token_value, str->id);
            return str->id;
        }
    }

    printf("정상: 이전에 선언되지 않은 Struct Name <%d, %d>입니다. 계속 진행합니다.\n", node->son->token.token_number, node->son->token.token_value);

    Struct_info * str = malloc(sizeof(Struct_info));
    str->name = node->son->token.token_value;
    str->id = struct_id_count++;

    str->size = 0;
    str->alignment = 0;
    str->members = NULL;

    return struct_add(str, STRUCT_TABLE_STACK_TOP);
}

void fill_struct_member(Node * node) {

    Struct_info * str = struct_finder_from_struct_id(node->son->token.token_value);

    if (str->members != NULL) {
        printf("오류: 이미 정의한 구조채를 재정의하고 있습니다. 종료합니다.\n");
        exit(1);
    }
        
    Node * mem_node = node->son->brother->son;
    Str_mem_info * mem_info = malloc(sizeof(Str_mem_info));
    mem_info->name = mem_node->son->brother->token.token_value;
    mem_info->type_tree = copy_tree(mem_node->son->son);
    mem_info->offset = str->size;
    mem_info->next_mem = NULL;
        
    int member_size = type_tree_size(mem_info->type_tree);
    if (member_size == 0) {
        printf("오류: 정의되지 않아 크기가 0인 구조체를 사용하고 있습니다. 종료합니다.");
        exit(1);
    }
    str->size = member_size;
    //str->alignment = align_size(mem_info->type_tree, str->alignment);
    str->members = mem_info;
        
        // alignment는 만들어만 두고 사용 구현은 나중에 할 것.

    while (mem_node->brother != NULL) {
        mem_node = mem_node->brother;
            
        Str_mem_info * next_mem_info = malloc(sizeof(Str_mem_info));
        next_mem_info->name = mem_node->son->brother->token.token_value;
        next_mem_info->type_tree = copy_tree(mem_node->son->son);
        next_mem_info->offset = str->size;
        next_mem_info->next_mem = NULL;
        
        int member_size = type_tree_size(next_mem_info->type_tree);
        if (member_size == 0) {
            printf("오류: 정의되지 않아 크기가 0인 구조체를 사용하고 있습니다. 종료합니다.");
            exit(1);
        }
        str->size += member_size;
        //str->alignment = align_size(next_mem_info->type_tree, str->alignment);
        //cur_mem_info->members = next_mem;
        mem_info->next_mem = next_mem_info;
        mem_info = next_mem_info;


    }
}


void struct_checker (Node * node) {
    printf("struct_checker Start: Node <%d, %d>\n", node->token.token_number, node->token.token_value);


    // *** IN ***
    if (node->token.token_number == NT_BLOCK) {
        push_struct();

    } else if (node->token.token_number == NT_STRUCT_DECLR) {
        int str_id = struct_maker(node);
        node->son->token.token_value = str_id;

    } else if (node->token.token_number == KW_STRUCT) {
        Struct_info * str = struct_finder_from_struct_name(node->token.token_value);
        node->token.token_value = str->id;
    } else if (node->token.token_number == NT_DOT) {
        node->son->token.token_number = STRUCT_MEMBER;
    } else if (node->token.token_number == NT_ARROW) {
        node->son->token.token_number = STRUCT_MEMBER;
    }


    // *** CALL SON ***
    if (node->son != NULL) {
        struct_checker(node->son);
    }


    // *** OUT ***
    if (node->token.token_number == NT_BLOCK) {
        pop_struct();

    } else if (node->token.token_number == NT_STRUCT_DECLR) {
        if (node->son->brother != NULL) fill_struct_member(node);

        tree_malloc_cleaner(node->son);
        
        
        if (node->brother != NULL) {
            Node * next_node = node->brother;
            node->son = next_node->son;
            node->brother = next_node->brother;
            node->token.token_number = next_node->token.token_number;
            node->token.token_value = next_node->token.token_value;
            free(next_node);        // brother를 node 자리에 당겨왔으므로 다시 함수호출해 brother였던 노드를 처리한다.
                                            // 윗줄의 함수호출 수행을 통해, 노드의 son과 brother가 전부 처리 완료된 후 이 라인으로 돌아온다. (parent까지 순회하며 처리하지는 않는다.)
            struct_checker(node);     // 따라서 여기서 리턴하여 son과 brother의 함수호출을 다시 중복 수행하지 않도록 한다.
        } else {
            node->son = NULL;
            node->brother = NULL;
            node->token.token_number = NT_CONTENT;
            node->token.token_value = 0;
        }

        return;

    }


    // *** CALL BROTHER ***
    if (node->brother != NULL) {
        struct_checker(node->brother);
    }
}





/* *********************************************
************************************************
************************************************
***********                          ***********
***********    SYMBOL TABLE STACK    ***********
***********                          ***********
************************************************
************************************************
********************************************* */

int symbol_id_count = 1;


Symbol_table ** symbol_table_stack; // 사용중인 심볼테이블
int symbol_table_stack_limit;
int symbol_table_stack_count;

Symbol_table ** symbol_table_list;  // pop된 심볼테이블
int symbol_table_list_limit;
int symbol_table_list_count;



Symbol_table * func_table;

int func_depth = 0;

Node * current_func_typetree = NULL;



int type_rank_change(int type, int direction) {
    if (direction == 0) {   // type to rank
        if (type == KW_INT) return 6;
        else if (type == KW_LONG) return 9;
        else if (type == KW_SHORT) return 3;
        else if (type == KW_CHAR) return 1;
    } else if (direction == 1) {    // rank to type
        if (type == 6) return KW_INT;
        else if (type == 9) return KW_LONG;
        else if (type == 3) return KW_SHORT;
        else if (type == 1) return KW_CHAR;
    }
}

int type_size_calc(Node * type) {
    if (type->token.token_number == KW_INT) return 4;
    else if (type->token.token_number == KW_LONG) return 4;
    else if (type->token.token_number == KW_POINTER) return 4;
    else if (type->token.token_number == KW_SHORT) return 2;
    else if (type->token.token_number == KW_CHAR) return 1;
    else if (type->token.token_number == TYPE_ARRAY) return atoi(lexval_finder(type->token.token_value));
    else if (type->token.token_number == TYPE_BYTEWIDTH) return type->token.token_value;
    else if (type->token.token_number == KW_VOID) return 0;
    else if (type->token.token_number == KW_STRUCT) return struct_finder_from_struct_id(type->token.token_value)->size;
    else return 0;
}

int type_tree_size(Node * node) {
    int size = 0;
    int current_size;
    current_size = type_size_calc(node);

    if (node->token.token_number == KW_POINTER) return current_size;

    if (node->token.token_number == TYPE_ARRAY) {
        size = current_size * type_tree_size(node->son);
    } else {
        if (node->son != NULL) size = current_size + type_tree_size(node->son);
        else if (node->brother != NULL) size = current_size + type_tree_size(node->brother);
        else size = current_size;
    }

    return size;
}


void push() {
    printf("Pushing Start. Current Table stack count: %d\n", symbol_table_stack_count);
    Symbol_table * table = malloc(sizeof(Symbol_table));
    table->limit = 8;
    table->count = 0;
    table->symbols = malloc(sizeof(Symbol_info *) * 8);

    symbol_table_stack[symbol_table_stack_count++] = table;
    
    if (symbol_table_stack_count == symbol_table_stack_limit) {
        symbol_table_stack_limit = symbol_table_stack_limit * 2;
        symbol_table_stack = realloc(symbol_table_stack, sizeof(Symbol_table*) * symbol_table_stack_limit);
    }

    printf("Pushing Finish. Current Table stack count: %d\n", symbol_table_stack_count);
}

void pop() {
    printf("Popping\n");
    symbol_table_list[symbol_table_list_count++] = symbol_table_stack[--symbol_table_stack_count];
    symbol_table_stack[symbol_table_stack_count] = NULL;

    
    if (symbol_table_list_count == symbol_table_list_limit) {
        symbol_table_list_limit *= 2;
        symbol_table_list = realloc(symbol_table_list, sizeof(Symbol_table*) * symbol_table_list_limit);
    }
    
    if ((symbol_table_stack_count <= symbol_table_stack_limit / 4) && (symbol_table_stack_count > 0)) {
        symbol_table_stack_limit /= 2;
        symbol_table_stack = realloc(symbol_table_stack, sizeof(Symbol_table*) * symbol_table_stack_limit);
    }
}

int symbol_add(Symbol_info * symbol, Symbol_table * table) {
    table->symbols[table->count++] = symbol;
    
    if (table->count == table->limit) {
        table->limit *= 2;
        table->symbols = realloc(table->symbols, sizeof(Symbol_info*) * table->limit);
    }

    return table->symbols[table->count - 1]->id;
}





int symbol_maker(Node * declr_node) {
    Node * ident_node = declr_node->son;

    while (ident_node->token.token_number != IDENT) {
        ident_node = get_brother(ident_node);
    }

    printf("Symbol Making IDENT %d\n", ident_node->token.token_value);


    if (ident_node->brother == NULL || (ident_node->brother != NULL && ident_node->brother->token.token_number != NT_PARAM_LIST)) { // !!!변수 선언일 경우!!!
        printf("선언되는 IDENT는 변수입니다.\n");

        // ***** linkage 변수 처리부분 시작!!! *****
        if (declr_node->token.token_number == NT_VAR_DECLR && (func_depth == 0 || declr_node->son->son->brother->token.token_value == 1)) { // linkage가 있는 변수의 경우. (함수 깊이가 0 || EXTERN 키워드가 있음)
            // 현재 스코프에 같은 이름의 변수가 있고 extern이 아닐 경우. 있다면 오류.
            Symbol_table * top_table = SYMBOL_TABLE_STACK_TOP;

            for (int j = 0; j <= top_table->count - 1; j++) {        // 테이블 내부 순회
                Symbol_info * symbol = top_table->symbols[j];
                printf("DEBUG. j: %d\n", j);
                if (symbol == NULL) {
                    printf("DEBUG. Table[%d] is NULL. Break.\n", j);
                    break;
                } else if ((ident_node->token.token_value == symbol->name) && (symbol->is_linkage == 0)) {
                    printf("오류: 이미 linkage가 없도록 선언된 Symbol Name <%d, %d>입니다. 종료합니다.\n", ident_node->token.token_number, ident_node->token.token_value);
                    exit(1);
                }
            }

            for (int j = 0; j <= func_table->count - 1; j++) {        // 함수 테이블 순회 <- linkage table로 이름 바꿀것
                Symbol_info * func_symbol = func_table->symbols[j];
                printf("DEBUG. j: %d\n", j);
                if (ident_node->token.token_value == func_symbol->name) {
                    if (func_symbol->is_func == 1) {
                        printf("오류: 이전에 함수로 선언된 Name입니다: Symbol Name <%d, %d>.\n", ident_node->token.token_number, ident_node->token.token_value);
                        exit(1);
                    }
                    
                    printf("이전에 선언된 적이 있는 linkage 변수입니다: Symbol Name <%d, %d>. 새로운 심볼을 생성하지 않고, 해당 변수의 심볼을 이용합니다.\n", ident_node->token.token_number, ident_node->token.token_value);

                    Node * input_node_typetree = get_type_tree_from_var_declr(declr_node, ident_node);
                    if (compare_tree(input_node_typetree, func_symbol->type_tree) == 0) {
                        printf("오류: 이전에 선언된 linkage 변수의 타입과 다른 타입으로 선언되었습니다.\n");
                        printf("이전에 선언된 linkage 변수의 타입 트리:\n");
                        bin_tree_printer(func_symbol->type_tree);
                        printf("새로 선언된 linkage 변수의 타입 트리:\n");
                        bin_tree_printer(input_node_typetree);
                        tree_malloc_cleaner(input_node_typetree);
                        exit(1);
                    } else {
                        tree_malloc_cleaner(input_node_typetree);
                        printf("정상:이전에 선언된 linkage 변수의 타입과 같은 타입으로 선언되었습니다.\n");
                    }


                    
                    if ((declr_node->son->son->token.token_value == 1) && (func_symbol->is_global == 1)) {
                        printf("오류: 이전에 global == 1로 선언된 변수를 static으로 재선언(global == 0)했습니다. 종료합니다.\n");                            
                        exit(1);
                    } else if (((declr_node->son->son->token.token_value == 0) && (declr_node->son->son->brother->token.token_value == 0)) && (func_symbol->is_global == 0)) {
                        printf("오류: 이전에 global == 0로 선언된 변수를 키워드 없이 재선언(global == 1)했습니다. 종료합니다.\n");                            
                        exit(1);
                    }


                    if((ident_node->brother->son != NULL) && (ident_node->brother->son->brother->token.token_number == NUM_INT || ident_node->brother->son->brother->token.token_number == NUM_LONG || ident_node->brother->son->brother->token.token_number == NUM_UINT || ident_node->brother->son->brother->token.token_number == NUM_ULONG || ident_node->brother->son->brother->token.token_number == NT_INIT || ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) { // init_option = 1로 재선언한 경우 
                        if (func_symbol->init_option == 1) {
                            printf("오류: 초기값이 확정된 변수를 재선언하며 다시 초기값을 설졍하려고 합니다. 종료합니다.\n");
                            exit(1);
                        } 
                        
                        if ((func_symbol->type_tree->token.token_number == TYPE_ARRAY && func_symbol->type_tree->son->brother != NULL && func_symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열인 경우. 문자열을 ascii 배열로 바꾼다.
                            char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                            Node * init = string_to_init(string);
                            tree_malloc_cleaner(ident_node->brother->son->brother->son);
                            free(ident_node->brother->son->brother);
                            ident_node->brother->son->brother = init;

                        } else if ((func_symbol->type_tree->token.token_number == KW_POINTER && func_symbol->type_tree->son->token.token_number == KW_NOSIGN && func_symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열이며 char 포인터에 넣는 경우. 문자열을 ascii 배열로 바꾼다.
                            char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                            Symbol_info * str_symbol = string_to_symbol(string);

                            tree_malloc_cleaner(ident_node->brother->son->brother->son);
                            free(ident_node->brother->son->brother);
                            ident_node->brother->son->brother = node_maker(NULL, NULL, SEM_SYMBOL, str_symbol->id);
                        }
                        
                         if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NUM_INT || ident_node->brother->son->brother->token.token_number == NUM_LONG || ident_node->brother->son->brother->token.token_number == NUM_UINT || ident_node->brother->son->brother->token.token_number == NUM_ULONG)) { 
                            // 초기값이 상수인 경우
                            if (func_symbol->type_tree->token.token_number == KW_POINTER && atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)) != 0) {
                                printf("오류: 포인터에 널 포인트 초기값이 아닌 정수를 대입하려 시도하고 있습니다. 종료합니다.\n");
                                exit(1);
                            } else if (func_symbol->type_tree->token.token_number == TYPE_ARRAY) {
                                printf("오류: 배열 타입 변수에 배열이 아닌 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                                exit(1);
                            }
                            printf("이전 init_option이 %d이었던 변수의 초기값을 설정했습니다.\n", func_symbol->init_option);
                            func_symbol->init_option = 1;
                            char cut_val[12];
                            snprintf(cut_val, sizeof(cut_val), "%d", value_cut_typesize(atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)), func_symbol->type_tree));
                            int type_set_init_value = lexval_manager(cut_val);
                            func_symbol->init_value = type_set_init_value;    // 주의: 실제 상수값이 아니라 lexeme number이 저장된다. lexval_manager에서 꺼내 사용해야 함!
                         } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NT_INIT || ident_node->brother->son->brother->token.token_number == KW_STRUCT)) { // 초기값이 상수인 경우
                            // 초기값이 배열.
                            if (func_symbol->type_tree->token.token_number != TYPE_ARRAY && func_symbol->type_tree->token.token_number != KW_STRUCT) {
                                printf("오류: 배열 타입이 아닌 변수에 배열 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                                exit(1);
                            }
                            func_symbol->init_option = 1;
                            func_symbol->init_val_list = static_init_type_checker(func_symbol->type_tree, ident_node->brother->son->brother);
                        } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == SEM_SYMBOL)) {
                            // 초기값이 포인터.
                            if (!(func_symbol->type_tree->token.token_number == KW_POINTER && func_symbol->type_tree->son->token.token_number == KW_NOSIGN && func_symbol->type_tree->son->brother->token.token_number == KW_CHAR)) {
                                printf("오류: 문자열 포인터 타입이 아닌 변수에 문자열을 대입하려 시도하고 있습니다. 종료합니다.\n");
                                exit(1);
                            }
                            func_symbol->init_option = 1;
                            func_symbol->init_val_list = copy_tree(ident_node->brother->son->brother);
                        } else {    // 초기값이 있지만 상수가 아닌경우
                            printf("오류: extern 키워드가 있는 파일 스코프 변수는 초기값으로 상수 외의 값을 가질 수 없습니다. 종료합니다.\n");
                            exit(1);
                        }

                    } else if (!(declr_node->son->son->brother->token.token_value == 1) && (ident_node->brother->son == NULL)) { // init_option = 2로 재선언한 경우 
                        if (func_symbol->init_option == 3) {
                            printf("이전 init_option이 %d이었던 변수의 option을 2로 설정했습니다.\n", func_symbol->init_option);
                            func_symbol->init_option = 2;
                        }
                    }
                    

                    int added_symbol_id = symbol_add(func_symbol, SYMBOL_TABLE_STACK_TOP);

                    return added_symbol_id;
                    // 이전에 선언된 linkage 변수 처리 끝.
                }
            }

            printf("이전에 선언되지 않은 linkage 변수 Symbol Name <%d, %d>입니다. 새로운 심볼을 생성해 저장합니다.\n", ident_node->token.token_number, ident_node->token.token_value);

            // ***** 심볼 만들어 정보 채우기 *****
            Symbol_info * symbol = malloc(sizeof(Symbol_info));
            symbol->name = ident_node->token.token_value;
            symbol->id = symbol_id_count++;
            symbol->type_tree = get_type_tree_from_var_declr(declr_node, ident_node);    // 이후 확장할 것. 형식도 enum으로 개선하고...
            symbol->size = type_tree_size(symbol->type_tree);               // 수정 및 처리가 필요할듯.
            symbol->location.type = 0;
            symbol->location.location = 0;
            symbol->is_func = 0;
            symbol->having_body = 0;
            symbol->is_linkage = 1;
            symbol->is_global = 0;
            symbol->init_option = 0;
            symbol->init_value = 0;
            symbol->init_val_list = NULL;
            

            // ***** 심볼을 테이블에 저장 *****
            symbol_add(symbol, func_table);
            int added_symbol_id = symbol_add(symbol, SYMBOL_TABLE_STACK_TOP);


            // ***** 저장한 심볼을 프린트하기 *****
            printf("\n***** Symbol Making End. Made Symbol's info: *****\n");
            printf("\tName: %d\n", symbol->name);
            printf("\tID: %d\n", symbol->id);
            printf("\tType Tree:\n");
            bin_tree_printer(symbol->type_tree);
            printf("\tSize: %d\n", symbol->size);
            printf("\tLocation.Type: %d\n", symbol->location.type);
            printf("\tLocation.Location: %d\n", symbol->location.location);
            printf("\tIs Function: NO\n");
            printf("\tHaving Body: NO (It's only about function.)\n");
            printf("\tIs Linkage: YES\n");


            if (func_depth == 0) {  // 파일 스코프인 경우

                if (declr_node->son->son->token.token_value == 1) { // static 키워드가 있는 경우
                    symbol->is_global = 0;
                    printf("\tIs Global: NO\n");

                    if ((symbol->type_tree->token.token_number == TYPE_ARRAY && symbol->type_tree->son->brother != NULL && symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열인 경우. 문자열을 ascii 배열로 바꾼다.
                        char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                        Node * init = string_to_init(string);
                        tree_malloc_cleaner(ident_node->brother->son->brother->son);
                        free(ident_node->brother->son->brother);
                        ident_node->brother->son->brother = init;

                    } else if ((symbol->type_tree->token.token_number == KW_POINTER && symbol->type_tree->son->token.token_number == KW_NOSIGN && symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열이며 char 포인터에 넣는 경우. 문자열을 ascii 배열로 바꾼다.
                        char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                        Symbol_info * str_symbol = string_to_symbol(string);

                        tree_malloc_cleaner(ident_node->brother->son->brother->son);
                        free(ident_node->brother->son->brother);
                        ident_node->brother->son->brother = node_maker(NULL, NULL, SEM_SYMBOL, str_symbol->id);
                    }

                    if (ident_node->brother->son == NULL) { // 초기값이 없는 경우. 
                        symbol->init_option = 2;
                        symbol->init_value = 0;
                    } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NUM_INT || ident_node->brother->son->brother->token.token_number == NUM_LONG || ident_node->brother->son->brother->token.token_number == NUM_UINT || ident_node->brother->son->brother->token.token_number == NUM_ULONG)) { // 초기값이 상수인 경우
                        if (symbol->type_tree->token.token_number == KW_POINTER && atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)) != 0) {
                            printf("오류: 포인터에 널 포인트 초기값이 아닌 정수를 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        } else if (symbol->type_tree->token.token_number == TYPE_ARRAY) {
                            printf("오류: 배열 타입 변수에 배열이 아닌 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        }
                        symbol->init_option = 1;
                        char cut_val[12];
                        snprintf(cut_val, sizeof(cut_val), "%d", value_cut_typesize(atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)), symbol->type_tree));
                        int type_set_init_value = lexval_manager(cut_val);
                        symbol->init_value = type_set_init_value;    // 주의: 실제 상수값이 아니라 lexeme number이 저장된다. lexval_manager에서 꺼내 사용해야 함!
                    } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NT_INIT || ident_node->brother->son->brother->token.token_number == KW_STRUCT)) { // 초기값이 상수인 경우
                        // 초기값이 배열.
                        if (symbol->type_tree->token.token_number != TYPE_ARRAY && symbol->type_tree->token.token_number != KW_STRUCT) {
                            printf("오류: 배열 타입이 아닌 변수에 배열 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        }
                        symbol->init_option = 1;
                        symbol->init_val_list = static_init_type_checker(symbol->type_tree, ident_node->brother->son->brother);
                    } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == SEM_SYMBOL)) {
                        // 초기값이 포인터.
                        if (!(symbol->type_tree->token.token_number == KW_POINTER && symbol->type_tree->son->token.token_number == KW_NOSIGN && symbol->type_tree->son->brother->token.token_number == KW_CHAR)) {
                            printf("오류: 문자열 포인터 타입이 아닌 변수에 문자열을 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        }
                        symbol->init_option = 1;
                        symbol->init_val_list = copy_tree(ident_node->brother->son->brother);
                    } else {    // 초기값이 있지만 상수가 아닌경우
                        printf("오류: static 키워드가 있는 파일 스코프 변수는 초기값으로 상수 외의 값을 가질 수 없습니다. 종료합니다.\n");
                        exit(1);
                    }

                } else if (declr_node->son->son->brother->token.token_value == 1) { // extern 키워드가 있는 경우
                    symbol->is_global = 1;
                    printf("\tIs Global: YES\n");

                    if ((symbol->type_tree->token.token_number == TYPE_ARRAY && symbol->type_tree->son->brother != NULL && symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열인 경우. 문자열을 ascii 배열로 바꾼다.
                        char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                        Node * init = string_to_init(string);
                        tree_malloc_cleaner(ident_node->brother->son->brother->son);
                        free(ident_node->brother->son->brother);
                        ident_node->brother->son->brother = init;

                    } else if ((symbol->type_tree->token.token_number == KW_POINTER && symbol->type_tree->son->token.token_number == KW_NOSIGN && symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열이며 char 포인터에 넣는 경우. 문자열을 ascii 배열로 바꾼다.
                        char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                        Symbol_info * str_symbol = string_to_symbol(string);

                        tree_malloc_cleaner(ident_node->brother->son->brother->son);
                        free(ident_node->brother->son->brother);
                        ident_node->brother->son->brother = node_maker(NULL, NULL, SEM_SYMBOL, str_symbol->id);
                    }
                    
                    if (ident_node->brother->son == NULL) { // 초기값이 없는 경우. 
                        symbol->init_option = 3;
                        symbol->init_value = 0;
                    } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NUM_INT || ident_node->brother->son->brother->token.token_number == NUM_LONG || ident_node->brother->son->brother->token.token_number == NUM_UINT || ident_node->brother->son->brother->token.token_number == NUM_ULONG)) { // 초기값이 상수인 경우
                        if (symbol->type_tree->token.token_number == KW_POINTER && atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)) != 0) {
                            printf("오류: 포인터에 널 포인트 초기값이 아닌 정수를 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        } else if (symbol->type_tree->token.token_number == TYPE_ARRAY) {
                            printf("오류: 배열 타입 변수에 배열이 아닌 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        }
                        symbol->init_option = 1;
                        char cut_val[12];
                        snprintf(cut_val, sizeof(cut_val), "%d", value_cut_typesize(atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)), symbol->type_tree));
                        int type_set_init_value = lexval_manager(cut_val);
                        symbol->init_value = type_set_init_value;    // 주의: 실제 상수값이 아니라 lexeme number이 저장된다. lexval_manager에서 꺼내 사용해야 함!
                    } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NT_INIT || ident_node->brother->son->brother->token.token_number == KW_STRUCT)) { // 초기값이 상수인 경우
                        // 초기값이 배열.
                        if (symbol->type_tree->token.token_number != TYPE_ARRAY && symbol->type_tree->token.token_number != KW_STRUCT) {
                            printf("오류: 배열 타입이 아닌 변수에 배열 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        }
                        symbol->init_option = 1;
                        symbol->init_val_list = static_init_type_checker(symbol->type_tree, ident_node->brother->son->brother);
                    } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == SEM_SYMBOL)) {
                        // 초기값이 포인터.
                        if (!(symbol->type_tree->token.token_number == KW_POINTER && symbol->type_tree->son->token.token_number == KW_NOSIGN && symbol->type_tree->son->brother->token.token_number == KW_CHAR)) {
                            printf("오류: 문자열 포인터 타입이 아닌 변수에 문자열을 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        }
                        symbol->init_option = 1;
                        symbol->init_val_list = copy_tree(ident_node->brother->son->brother);
                    } else {    // 초기값이 있지만 상수가 아닌경우
                        printf("오류: extern 키워드가 있는 파일 스코프 변수는 초기값으로 상수 외의 값을 가질 수 없습니다. 종료합니다.\n");
                        exit(1);
                    }          

                } else {    // 키워드가 없는 경우
                    symbol->is_global = 1;
                    printf("\tIs Global: YES\n");

                    if ((symbol->type_tree->token.token_number == TYPE_ARRAY && symbol->type_tree->son->brother != NULL && symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열인 경우. 문자열을 ascii 배열로 바꾼다.
                        char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                        Node * init = string_to_init(string);
                        tree_malloc_cleaner(ident_node->brother->son->brother->son);
                        free(ident_node->brother->son->brother);
                        ident_node->brother->son->brother = init;

                    } else if ((symbol->type_tree->token.token_number == KW_POINTER && symbol->type_tree->son->token.token_number == KW_NOSIGN && symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열이며 char 포인터에 넣는 경우. 문자열을 ascii 배열로 바꾼다.
                        char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                        Symbol_info * str_symbol = string_to_symbol(string);

                        tree_malloc_cleaner(ident_node->brother->son->brother->son);
                        free(ident_node->brother->son->brother);
                        ident_node->brother->son->brother = node_maker(NULL, NULL, SEM_SYMBOL, str_symbol->id);
                    }
                    
                    if (ident_node->brother->son == NULL) { // 초기값이 없는 경우. 
                        symbol->init_option = 2;
                        symbol->init_value = 0;
                    } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NUM_INT || ident_node->brother->son->brother->token.token_number == NUM_LONG || ident_node->brother->son->brother->token.token_number == NUM_UINT || ident_node->brother->son->brother->token.token_number == NUM_ULONG)) { // 초기값이 상수인 경우
                        if (symbol->type_tree->token.token_number == KW_POINTER && atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)) != 0) {
                            printf("오류: 포인터에 널 포인트 초기값이 아닌 정수를 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        } else if (symbol->type_tree->token.token_number == TYPE_ARRAY) {
                            printf("오류: 배열 타입 변수에 배열이 아닌 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        }
                        symbol->init_option = 1;
                        char cut_val[12];
                        snprintf(cut_val, sizeof(cut_val), "%d", value_cut_typesize(atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)), symbol->type_tree));
                        int type_set_init_value = lexval_manager(cut_val);
                        symbol->init_value = type_set_init_value;    // 주의: 실제 상수값이 아니라 lexeme number이 저장된다. lexval_manager에서 꺼내 사용해야 함!
                    } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NT_INIT || ident_node->brother->son->brother->token.token_number == KW_STRUCT)) { // 초기값이 상수인 경우
                        // 초기값이 배열.
                        if (symbol->type_tree->token.token_number != TYPE_ARRAY && symbol->type_tree->token.token_number != KW_STRUCT) {
                            printf("오류: 배열 타입이 아닌 변수에 배열 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        }
                        symbol->init_option = 1;
                        symbol->init_val_list = static_init_type_checker(symbol->type_tree, ident_node->brother->son->brother);
                    } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == SEM_SYMBOL)) {
                        // 초기값이 포인터.
                        if (!(symbol->type_tree->token.token_number == KW_POINTER && symbol->type_tree->son->token.token_number == KW_NOSIGN && symbol->type_tree->son->brother->token.token_number == KW_CHAR)) {
                            printf("오류: 문자열 포인터 타입이 아닌 변수에 문자열을 대입하려 시도하고 있습니다. 종료합니다.\n");
                            exit(1);
                        }
                        symbol->init_option = 1;
                        symbol->init_val_list = copy_tree(ident_node->brother->son->brother);
                    } else {    // 초기값이 있지만 상수가 아닌경우
                        printf("오류: 키워드가 없는 파일 스코프 변수는 초기값으로 상수 외의 값을 가질 수 없습니다. 종료합니다.\n");
                        exit(1);
                    }
                }
            } else {
                symbol->is_global = 1;
                printf("\tIs Global: YES\n");
                if (ident_node->brother->son == NULL) { // 초기값이 없는 경우. 
                    symbol->init_option = 3;
                    symbol->init_value = 0;
                } else {    // 초기값이 있는 경우
                    printf("오류: extern 키워드가 있는 블록 스코프 변수는 초기값을 가질 수 없습니다. 종료합니다.\n");
                    exit(1);
                }     
                
            }
            
            printf("\tInitial Option: %d\n", symbol->init_option);
            printf("\tInitial Value: %d\n\n\n", symbol->init_value);

            

            return added_symbol_id;
        }
        // ***** linkage 변수 처리부분 끝!!! *****



        

        //ident_node->토큰밸류 와 같은 심볼네임이 있는지 현재 테이블 순회해 검토. 있다면 오류 발생.
        Symbol_table * top_table = SYMBOL_TABLE_STACK_TOP;
        for (int j = 0; j <= top_table->count - 1; j++) {        // 테이블 내부 순회
            Symbol_info * symbol = top_table->symbols[j];
            printf("DEBUG. j: %d\n", j);
            if (symbol == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                printf("DEBUG. Table[%d] is NULL. Break.\n", j);
                break;
            } else if (ident_node->token.token_value == symbol->name) {
                printf("오류: 이미 선언된 Symbol Name <%d, %d>입니다. 종료합니다.\n", ident_node->token.token_number, ident_node->token.token_value);
                exit(1);
            }
        }

        printf("정상: 이전에 선언되지 않은 Symbol Name <%d, %d>입니다. 계속 진행합니다.\n", ident_node->token.token_number, ident_node->token.token_value);

        // ***** 심볼 만들어 정보 채우기 *****
        Symbol_info * symbol = malloc(sizeof(Symbol_info));
        symbol->name = ident_node->token.token_value;
        symbol->id = symbol_id_count++;
        if (declr_node->token.token_number == NT_PARAM) {
            symbol->type_tree = get_type_tree_from_param_var_declr(declr_node, ident_node);
        } else {
            symbol->type_tree = get_type_tree_from_var_declr(declr_node, ident_node);    // 이후 확장할 것. 형식도 enum으로 개선하고...
        }
        symbol->size = type_tree_size(symbol->type_tree);               // 위의 while문에서 typetree 만드는 함수도 만들어 호출하면 좋을것 같음.
        symbol->location.type = 0;
        symbol->location.location = 0;
        symbol->is_func = 0;
        symbol->having_body = 0;
        symbol->is_linkage = 0;
        symbol->is_global = 0;
        symbol->init_option = 0;
        symbol->init_value = 0;
        symbol->init_val_list = NULL;

        if (declr_node->son->son != NULL && declr_node->son->son->token.token_number == KW_STATIC && declr_node->son->son->token.token_value == 1) { // static 키워드가 있는 경우
            symbol->init_option = 1;

            if ((symbol->type_tree->token.token_number == TYPE_ARRAY && symbol->type_tree->son->brother != NULL && symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열이며 char 배열에 넣는 경우. 문자열을 ascii 배열로 바꾼다.
                char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                Node * init = string_to_init(string);
                tree_malloc_cleaner(ident_node->brother->son->brother->son);
                free(ident_node->brother->son->brother);
                ident_node->brother->son->brother = init;

            } else if ((symbol->type_tree->token.token_number == KW_POINTER && symbol->type_tree->son->token.token_number == KW_NOSIGN && symbol->type_tree->son->brother->token.token_number == KW_CHAR) && (ident_node->brother->son != NULL && ident_node->brother->son->brother->token.token_number == NT_EXP && ident_node->brother->son->brother->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열이며 char 포인터에 넣는 경우. 문자열을 ascii 배열로 바꾼다.
                char * string = lexval_finder(ident_node->brother->son->brother->son->token.token_value);
                Symbol_info * str_symbol = string_to_symbol(string);

                tree_malloc_cleaner(ident_node->brother->son->brother->son);
                free(ident_node->brother->son->brother);
                ident_node->brother->son->brother = node_maker(NULL, NULL, SEM_SYMBOL, str_symbol->id);
            }

            if (ident_node->brother->son == NULL) { // 초기값이 없는 경우. 
                symbol->init_value = 0;
            } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NUM_INT || ident_node->brother->son->brother->token.token_number == NUM_LONG || ident_node->brother->son->brother->token.token_number == NUM_UINT || ident_node->brother->son->brother->token.token_number == NUM_ULONG)) { // 초기값이 상수인 경우
                if (symbol->type_tree->token.token_number == KW_POINTER && atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)) != 0) {
                    printf("오류: 포인터에 널 포인트 초기값이 아닌 정수를 대입하려 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                } else if (symbol->type_tree->token.token_number == TYPE_ARRAY) {
                    printf("오류: 배열 타입 변수에 배열이 아닌 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
                char cut_val[12];
                snprintf(cut_val, sizeof(cut_val), "%d", value_cut_typesize(atoi(lexval_finder(ident_node->brother->son->brother->token.token_value)), symbol->type_tree));
                int type_set_init_value = lexval_manager(cut_val);
                symbol->init_value = type_set_init_value;    // 주의: 실제 상수값이 아니라 lexeme number이 저장된다. lexval_manager에서 꺼내 사용해야 함!
                
            } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == NT_INIT || ident_node->brother->son->brother->token.token_number == KW_STRUCT)) {
                // 초기값이 배열.
                if (symbol->type_tree->token.token_number != TYPE_ARRAY && symbol->type_tree->token.token_number != KW_STRUCT) {
                    printf("오류: 배열 타입이 아닌 변수에 배열 초기값을 대입하려 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
                symbol->init_option = 1;
                symbol->init_val_list = static_init_type_checker(symbol->type_tree, ident_node->brother->son->brother);
            } else if ((ident_node->brother->son->brother != NULL) && (ident_node->brother->son->brother->token.token_number == SEM_SYMBOL)) {
                // 초기값이 포인터.
                if (!(symbol->type_tree->token.token_number == KW_POINTER && symbol->type_tree->son->token.token_number == KW_NOSIGN && symbol->type_tree->son->brother->token.token_number == KW_CHAR)) {
                    printf("오류: 문자열 포인터 타입이 아닌 변수에 문자열을 대입하려 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
                symbol->init_option = 1;
                symbol->init_val_list = copy_tree(ident_node->brother->son->brother);
            } else {    // 초기값이 있지만 상수가 아닌경우
                printf("오류: static 키워드가 있는 블록 스코프 변수는 초기값으로 상수 외의 값을 가질 수 없습니다. 종료합니다.\n");
                exit(1);
            }
        } else {
            symbol->init_option = 0;
            symbol->init_value = 0;
        }

        // ***** 심볼을 테이블에 저장 *****
        int added_symbol_id = symbol_add(symbol, SYMBOL_TABLE_STACK_TOP);

        // ***** 저장한 심볼을 프린트하기 *****
        printf("\n***** Symbol Making End. Made Symbol's info: *****\n");
        printf("\tName: %d\n", symbol->name);
        printf("\tID: %d\n", symbol->id);
        printf("\tType Tree's Top: %d\n", symbol->type_tree->token.token_number);
        printf("\tSize: %d\n", symbol->size);
        printf("\tLocation.Type: %d\n", symbol->location.type);
        printf("\tLocation.Location: %d\n", symbol->location.location);
        printf("\tIs Function: NO\n");
        printf("\tHaving Body: NO (It's only about function.)\n");
        printf("\tIs Linkage: NO\n");
        printf("\tIs Global: NO\n");
        printf("\tInitial Option: %d\n", symbol->init_option);
        printf("\tInitial Value: %d\n\n\n", symbol->init_value);

        return added_symbol_id;
        // 변수 선언 끝!


    } else { // !!!함수 선언일 경우!!!
        printf("선언되는 IDENT는 함수입니다.\n");
        // 이 함수가 이전에 변수로 선언된 적이 있는지 확인.
        Symbol_table * top_table = SYMBOL_TABLE_STACK_TOP;
        for (int j = 0; j <= top_table->count - 1; j++) {        // 테이블 내부 순회
            printf("DEBUG. j: %d\n", j);
            Symbol_info * symbol = top_table->symbols[j];
            if (symbol == NULL) {     
                printf("DEBUG. Table[%d] is NULL. Break.\n", j);
                break;
            } else if (ident_node->token.token_value == symbol->name && symbol->is_func == 0) {
                printf("오류: 이미 변수로 선언된 Symbol Name <%d, %d>을, 함수로 다시 선언 시도하고 있습니다. 종료합니다.\n", ident_node->token.token_number, ident_node->token.token_value);
                exit(1);
            }
        }

        Node * func_ret_type = declr_node->son->son->brother->brother;
        if (func_ret_type->son->token.token_number == TYPE_ARRAY) {
            printf("오류: 함수의 리턴 타입을 배열로 선언하고 있습니다. 종료합니다.\n");
            exit(1);
        }
        Node * param_node =ident_node->brother->son;
        while (param_node != NULL) {
            if (param_node->son->son->token.token_number == TYPE_ARRAY) {
                param_node->son->son->token.token_number = KW_POINTER;  // ast 자체에서 배열->포인터로 바꾸므로 이후 파라미터 심볼 등록 등에서 자동으로 포인터 타입으로 등록된다.
                param_node->son->son->token.token_value = 0;
            }
            param_node = param_node->brother;
        }

        // 이 함수가 이전에 함수로 선언된 적이 있는지 확인.
        for (int j = 0; j <= func_table->count - 1; j++) {        // 함수 테이블 순회
            printf("DEBUG. j: %d\n", j);
            Symbol_info * func_symbol = func_table->symbols[j];

            if (ident_node->token.token_value == func_symbol->name) {
                if (func_symbol->is_func == 0) {
                    printf("오류: 이전에 linkage가 있는 변수로 선언된 Name입니다: Symbol Name <%d, %d>.\n", ident_node->token.token_number, ident_node->token.token_value);
                    exit(1);
                }

                printf("이전에 선언된 적이 있는 함수입니다: Symbol Name <%d, %d>. 새로운 심볼을 생성하지 않고, 해당 함수의 심볼을 이용합니다.\n", ident_node->token.token_number, ident_node->token.token_value);

                Node * input_node_typetree = get_type_tree_from_func_declr(declr_node, ident_node);
                if (compare_tree(input_node_typetree, func_symbol->type_tree) == 0) {
                    printf("오류: 이전에 선언된 함수의 타입과 다른 타입으로 선언되었습니다.\n");
                    printf("이전에 선언된 함수의 타입 트리:\n");
                    bin_tree_printer(func_symbol->type_tree);
                    printf("새로 선언된 함수의 타입 트리:\n");
                    bin_tree_printer(input_node_typetree);
                    tree_malloc_cleaner(input_node_typetree);
                    exit(1);
                } else {
                    tree_malloc_cleaner(input_node_typetree);
                    printf("정상:이전에 선언된 함수의 타입과 같은 타입으로 선언되었습니다.\n");
                }

                if (func_symbol->is_global == 1 && declr_node->son->son->token.token_value == 1) {
                    printf("오류: 이전에 extern/키워드 없음으로 선언된 함수를 static으로 선언하고 있습니다. 종료합니다.\n");
                    exit(1);
                }

                if (func_symbol->having_body == 0) {  // 정의된적 없는 함수인 경우
                    if (ident_node->brother->brother != NULL && ident_node->brother->brother->token.token_number == NT_BLOCK) {
                        if (symbol_table_stack_count == 1) {
                            printf("정상: 함수가 정의되었습니다.\n");
                            func_symbol->having_body = 1;
                            func_symbol->location.type = 1;
                            func_symbol->location.location = func_symbol->name;
                        } else {
                            printf("오류: 스코프 베이스가 아닌 곳에서 함수 정의가 시도되었습니다.\n");
                            exit(1);
                        }
                    }
                } else {    // 정의된적 있는 함수인 경우
                    if (ident_node->brother->brother != NULL && ident_node->brother->brother->token.token_number == NT_BLOCK) {
                        printf("오류: 함수가 두 번 이상 정의되었습니다.\n");
                        exit(1);
                    }
                }

                int added_symbol_id = symbol_add(func_symbol, SYMBOL_TABLE_STACK_TOP);

                return added_symbol_id;
                // 이전에 선언된 함수 처리 끝.
            }
        }

        printf("이전에 선언되지 않은 함수 Symbol Name <%d, %d>입니다. 새로운 심볼을 생성해 저장합니다.\n", ident_node->token.token_number, ident_node->token.token_value);

        // ***** 심볼 만들어 정보 채우기 *****
        Symbol_info * symbol = malloc(sizeof(Symbol_info));
        symbol->name = ident_node->token.token_value;
        symbol->id = symbol_id_count++;
        symbol->type_tree = get_type_tree_from_func_declr(declr_node, ident_node);    // 이후 확장할 것. 형식도 enum으로 개선하고...
        symbol->size = type_tree_size(symbol->type_tree->son);               // 수정 및 처리가 필요할듯.
        symbol->location.type = 1;
        symbol->location.location = ident_node->token.token_value;
        symbol->is_func = 1;
        symbol->having_body = 0;
        symbol->is_linkage = 1;
        symbol->init_option = 0;
        symbol->init_value = 0;
        symbol->init_val_list = NULL;

        if (ident_node->brother->brother != NULL && ident_node->brother->brother->token.token_number == NT_BLOCK) {
            if (symbol_table_stack_count == 1) {
                symbol->having_body = 1;
                symbol->location.type = 1;
                symbol->location.location = ident_node->token.token_value;
            } else {
                printf("오류: 스코프 베이스가 아닌 곳에서 함수 정의가 시도되었습니다.");
                exit(1);
            }
        }

        if (declr_node->son->son->token.token_value == 1) { // static인 경우.
            symbol->is_global = 0;
        } else {
            symbol->is_global = 1;
        }

        

        // ***** 심볼을 테이블에 저장 *****
        symbol_add(symbol, func_table);
        int added_symbol_id = symbol_add(symbol, SYMBOL_TABLE_STACK_TOP);

        // ***** 저장한 심볼을 프린트하기 *****
        printf("\n***** Symbol Making End. Made Symbol's info: *****\n");
        printf("\tName: %d\n", symbol->name);
        printf("\tID: %d\n", symbol->id);
        printf("\tType Tree:\n");
        bin_tree_printer(symbol->type_tree);
        printf("\tSize: %d\n", symbol->size);
        printf("\tLocation.Type: %d\n", symbol->location.type);
        printf("\tLocation.Location: %d\n", symbol->location.location);
        printf("\tIs Function: YES\n");
        if(symbol->having_body == 1) {
            printf("\tHaving Body: YES\n");
        } else {
            printf("\tHaving Body: NO\n");
        }
        printf("\tIs Linkage: YES\n");
        if(symbol->is_global == 1) {
            printf("\tIs Global: YES\n");
        } else {
            printf("\tIs Global: NO\n");
        }
        printf("\tInit Option: 0 (It's only about variation.)\n");
        printf("\tInit Value: 0 (It's only about variation.)\n\n\n");
        

        return added_symbol_id;
    }

    
}

Symbol_info * symbol_finder_from_ident_node(Node * ident_node) {
    for (int i = symbol_table_stack_count - 1; i >= 0; i--) {      // 테이블 스택 순회
        Symbol_table * table = symbol_table_stack[i];

        for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
            Symbol_info * symbol = table->symbols[j];

            if (symbol == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                printf("DEBUG: symbol_table_stack[%d][%d] is NULL\n", i, j);
                break;
            } else if (ident_node->token.token_value == symbol->name) {
                printf("DEBUG: %d는 symbol_table_stack[%d][%d]에 정상적으로 선언된 심볼입니다.\n", ident_node->token.token_value, i, j);

                if (symbol->is_func == 0 && ident_node->brother != NULL && ident_node->brother->token.token_number == NT_ARG_LIST) {
                    printf("오류: 변수로 선언된 심볼(id: %d, name: %d)를, 노드 <%d, %d>에서 함수처럼 호출하고 있습니다.", symbol->id, symbol->name, ident_node->token.token_number, ident_node->token.token_value);
                    exit(1);
                } else if (symbol->is_func == 1 && (ident_node->brother == NULL || (ident_node->brother != NULL && ident_node->brother->token.token_number != NT_ARG_LIST))) {
                    printf("오류: 함수로 선언된 심볼(id: %d, name: %d)를, 노드 <%d, %d>에서 변수처럼 호출하고 있습니다.", symbol->id, symbol->name, ident_node->token.token_number, ident_node->token.token_value);
                    exit(1);
                }

                return symbol;
            }

            printf("DEBUG: symbol_table_stack[%d][%d]'s name is %d\n", i, j, symbol->name);
        }
    }

    printf("오류: 선언되지 않은 Symbol Name %d을 사용하려 합니다. 종료합니다.\n", ident_node->token.token_value);
    exit(1);    // 미선언 변수 사용 시도한 경우.
}

Symbol_info * symbol_finder_from_symbol_node(Node * symbol_node) {
    printf("DEBUG: 심볼을 찾기 위해 심볼 테이블 리스트를 순회합니다.\n");
    for (int i = symbol_table_list_count - 1; i >= 0; i--) {      // 테이블 스택 순회
        Symbol_table * table = symbol_table_list[i];
        for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
            Symbol_info * symbol = table->symbols[j];
            if (symbol == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                printf("DEBUG: symbol_table_list[%d][%d] is NULL\n", i, j);
                break;
            } else if (symbol_node->token.token_value == symbol->id) {
                printf("DEBUG: Symbol ID %d는 symbol_table_list[%d][%d]에 정상적으로 선언된 심볼입니다.\n", symbol_node->token.token_value, i, j);
                
                return symbol;
            }

            printf("DEBUG: symbol_table_list[%d][%d]'s name is %d\n", i, j, symbol->name);
        }
    }

    printf("DEBUG: 심볼 테이블 리스트에서 심볼을 찾지 못했습니다. 심볼 테이블 스택을 순회합니다.\n");
    for (int i = symbol_table_stack_count - 1; i >= 0; i--) {      // 테이블 스택 순회
        Symbol_table * table = symbol_table_stack[i];
        for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
            Symbol_info * symbol = table->symbols[j];
            if (symbol == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                printf("DEBUG: symbol_table_stack[%d][%d] is NULL\n", i, j);
                break;
            } else if (symbol_node->token.token_value == symbol->id) {
                printf("DEBUG: Symbol ID %d는 symbol_table_list[%d][%d]에 정상적으로 선언된 심볼입니다.\n", symbol_node->token.token_value, i, j);

                return symbol;
            }

            printf("DEBUG: symbol_table_stack[%d][%d]'s name is %d\n", i, j, symbol->name);
        }
    }

    printf("오류: 선언되지 않은 Symbol Name %d을 사용하려 합니다. 종료합니다.\n", symbol_node->token.token_value);
    exit(1);    // 미선언 변수 사용 시도한 경우.
}

Symbol_info * symbol_finder_from_symbol_id(int symbol_id) {
    if (symbol_id <= symbol_id_count) {
        printf("DEBUG: id가 명시변수 심볼 id 범위인 1~%d에 속하므로, 명시변수들 사이에서 심볼을 찾습니다.\n", symbol_id_count);
        printf("DEBUG: id가 %d인 심볼을 찾기 위해 심볼 테이블 리스트를 순회합니다.\n", symbol_id);
        for (int i = symbol_table_list_count - 1; i >= 0; i--) {      // 테이블 스택 순회
            Symbol_table * table = symbol_table_list[i];

            for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
                Symbol_info * symbol = table->symbols[j];

                if (symbol == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                    printf("DEBUG: symbol_table_list[%d][%d] is NULL\n", i, j);
                    break;
                } else if (symbol_id == symbol->id) {
                    printf("DEBUG: Symbol ID %d는 symbol_table_list[%d][%d]에 정상적으로 선언된 심볼입니다.\n", symbol_id, i, j);
                    
                    return symbol;
                }

                printf("DEBUG: symbol_table_list[%d][%d]'s name is %d\n", i, j, symbol->name);
            }
        }

        printf("DEBUG: 심볼 테이블 리스트에서 심볼을 찾지 못했습니다. 심볼 테이블 스택을 순회합니다.\n");
        for (int i = symbol_table_stack_count - 1; i >= 0; i--) {      // 테이블 스택 순회
            Symbol_table * table = symbol_table_stack[i];

            for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
                Symbol_info * symbol = table->symbols[j];

                if (symbol == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                    printf("DEBUG: symbol_table_stack[%d][%d] is NULL\n", i, j);
                    break;
                } else if (symbol_id == symbol->id) {
                    printf("DEBUG: Symbol ID %d는 symbol_table_list[%d][%d]에 정상적으로 선언된 심볼입니다.\n", symbol_id, i, j);
                    return symbol;
                }

                printf("DEBUG: symbol_table_stack[%d][%d]'s name is %d\n", i, j, symbol->name);
            }
        }

        printf("오류: 선언되지 않은 Symbol ID %d을 사용하려 합니다. 종료합니다.\n", symbol_id);
        exit(1);    // 미선언 변수 사용 시도한 경우.
        
    } else {
        printf("DEBUG: id가 임시변수 심볼 id 범위인 (%d + 1)~ 에 속하므로, 임시변수들 사이에서 심볼을 찾습니다.\n", symbol_id_count);
        
        for (int i = 0; i < temp_count - (symbol_id_count + 1); i++) {      // 테이블 스택 순회
            if (temp_table->symbols[i] != NULL && symbol_id == temp_table->symbols[i]->id) {
                printf("DEBUG: Symbol ID %d는 temp_table[%d]에 정상적으로 선언된 심볼입니다.\n", symbol_id, i);
                    
                return temp_table->symbols[i];
            }
        }

        printf("오류: 선언되지 않은 Symbol ID %d을 사용하려 합니다. 종료합니다.\n", symbol_id);
        exit(1);    // 미선언 변수 사용 시도한 경우.
    }
    
}

Symbol_info * symbol_finder_from_symbol_name(int symbol_name) {
    printf("DEBUG: NAME이 %d인 심볼을 찾기 위해 심볼 테이블 리스트를 순회합니다.\n", symbol_name);
    for (int i = symbol_table_list_count - 1; i >= 0; i--) {      // 테이블 스택 순회
        Symbol_table * table = symbol_table_list[i];

        for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
            Symbol_info * symbol = table->symbols[j];

            if (symbol == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                printf("DEBUG: symbol_table_list[%d][%d] is NULL\n", i, j);
                break;
            } else if (symbol_name == symbol->name) {
                printf("DEBUG: Symbol NAME %d는 symbol_table_list[%d][%d]에 정상적으로 선언된 심볼입니다.\n", symbol_name, i, j);
                return symbol;
            }

            printf("DEBUG: symbol_table_list[%d][%d]'s name is %d\n", i, j, symbol->name);
        }
    }

    printf("DEBUG: 심볼 테이블 리스트에서 심볼을 찾지 못했습니다. 심볼 테이블 스택을 순회합니다.\n");
    for (int i = symbol_table_stack_count - 1; i >= 0; i--) {      // 테이블 스택 순회
        Symbol_table * table = symbol_table_stack[i];

        for (int j = 0; j <= table->count - 1; j++) {        // 테이블 내부 순회
            Symbol_info * symbol = table->symbols[j];

            if (symbol == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
                printf("DEBUG: symbol_table_stack[%d][%d] is NULL\n", i, j);
                break;
            } else if (symbol_name == symbol->name) {
                printf("DEBUG: Symbol NAME %d는 symbol_table_list[%d][%d]에 정상적으로 선언된 심볼입니다.\n", symbol_name, i, j);
                return symbol;
            }

            printf("DEBUG: symbol_table_stack[%d][%d]'s name is %d\n", i, j, symbol->name);
        }
    }

    printf("오류: 선언되지 않은 Symbol NAME %d을 사용하려 합니다. 종료합니다.\n", symbol_name);
    exit(1);    // 미선언 변수 사용 시도한 경우.
}





void func_typetree_validate(Node * symbol_node) {
    Symbol_info * func_node = (symbol_finder_from_symbol_node(symbol_node));
    if (func_node->is_func == 1) {
                    Node * input_node_typetree_copy = symbol_node->brother->son;
                    Node * current_input_typetree = input_node_typetree_copy;
                    Node * func_typetree = func_node->type_tree->brother;
                    if (func_typetree->son->token.token_number == KW_NOPARAM) {
                        if (current_input_typetree == NULL) {
                            printf("정상:이전에 선언된 함수의 인자와 같은 인자로 호출했습니다.\n");
                        } else {
                            printf("오류: 이전에 선언된 NULL 함수를 인자를 가진 함수로 호출하고 있습니다.\n");
                            printf("이전에 선언된 함수의 인자 타입 트리:\n");
                            bin_tree_printer(func_node->type_tree->brother);
                            printf("호출하는 함수의 인자 타입 트리:\n");
                            bin_tree_printer(input_node_typetree_copy);
                            exit(1);
                        }
                        
                    } else {
                        if (current_input_typetree == NULL) {
                            printf("오류: 인자가 필요한 함수를 인자 없이 호출했습니다.\n");
                            exit(1);
                        } 

                        while (current_input_typetree != NULL) {
                            if (func_typetree == NULL) {
                                printf("오류: 이전에 선언된 함수의 인자 타입보다 많은 개수의 인자들로 호출하고 있습니다.\n");
                                printf("이전에 선언된 함수의 인자 타입 트리:\n");
                                bin_tree_printer(func_node->type_tree->brother);
                                printf("호출하는 함수의 인자 타입 트리:\n");
                                bin_tree_printer(input_node_typetree_copy);
                                exit(1);
                            }

                            if (current_input_typetree->son->son->token.token_number == KW_POINTER || func_typetree->son->token.token_number == KW_POINTER) {
                                if ((current_input_typetree->son->brother->token.token_number == NUM_INT || current_input_typetree->son->brother->token.token_number == NUM_UINT || current_input_typetree->son->brother->token.token_number == NUM_LONG || current_input_typetree->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(current_input_typetree->son->brother->token.token_value)) == 0) {
                                    Node * current_exp_content = current_input_typetree->son;
                                    Node * cast = node_maker(copy_tree(func_typetree->son), node_maker(current_exp_content, NULL, NT_EXP, 0), NT_CAST, 0);

                                    current_input_typetree->son = cast;
                                    current_input_typetree->token.token_number = NT_EXP;
                                    current_input_typetree->token.token_value = 0;
                                } else if (compare_tree(current_input_typetree->son->son, func_typetree->son)) {
                                } else if (((current_input_typetree->son->son->token.token_number == KW_POINTER && current_input_typetree->son->son->son->token.token_number == KW_VOID) && (func_typetree->son->token.token_number == KW_POINTER && func_typetree->son->son->token.token_number != KW_VOID)) || ((current_input_typetree->son->son->token.token_number == KW_POINTER && current_input_typetree->son->son->son->token.token_number != KW_VOID) && (func_typetree->son->token.token_number == KW_POINTER && func_typetree->son->son->token.token_number == KW_VOID))) {
                                    // 한 인자가 널 포인터, 다른 인자가 일반 포인터일 경우
                                    Node * current_exp_content = current_input_typetree->son;
                                    Node * cast = node_maker(copy_tree(func_typetree->son), node_maker(current_exp_content, NULL, NT_EXP, 0), NT_CAST, 0);
                                    current_input_typetree->son = cast;
                                    current_input_typetree->token.token_number = NT_EXP;
                                    current_input_typetree->token.token_value = 0;
                                                    
                                } else {
                                    printf("오류: 포인터에 다른 타입을 대입하려고 시도하고 있습니다. 종료합니다.\n");
                                    exit(1);
                                }
                            } else if (is_number(current_input_typetree->son->son) && is_number(func_typetree->son)) {
                                if (compare_tree(current_input_typetree->son->son, func_typetree->son) == 0) {
                                    Node * current_exp_content = current_input_typetree->son;
                                    Node * cast = node_maker(copy_tree(func_typetree->son), node_maker(current_exp_content, NULL, NT_EXP, 0), NT_CAST, 0);
                                    current_input_typetree->son = cast;
                                    current_input_typetree->token.token_number = NT_EXP;
                                    current_input_typetree->token.token_value = 0;
                                }
                            } else if ((current_input_typetree->son->son->token.token_number == KW_STRUCT) && (compare_tree(current_input_typetree->son->son, func_typetree->son))) {    // 두 피연산자가 동일한 구조체인 경우
                                
                            } else {
                                printf("오류: 정수도 포인터도 아닌 잘못된 타입을 대입하려고 시도하고 있습니다. 종료합니다.\n");
                                exit(1);
                            }

                            current_input_typetree = current_input_typetree->brother;
                            func_typetree = func_typetree->brother;

                        }
                        if (func_typetree != NULL) {
                            printf("오류: 이전에 선언된 함수의 인자 타입보다 적은 개수의 인자들로 호출하고 있습니다.\n");
                            printf("이전에 선언된 함수의 인자 타입 트리:\n");
                            bin_tree_printer(func_node->type_tree->brother);
                            printf("호출하는 함수의 인자 타입 트리:\n");
                            bin_tree_printer(input_node_typetree_copy);
                            exit(1);
                        } else {
                            printf("정상:이전에 선언된 함수의 인자와 같은 인자로 호출했습니다.\n");
                        }
                    }
                }
}


Node * get_type_tree_from_var_declr(Node * declr_node, Node * ident_node) {
    // return_type-param1_type-param2_type-param3_type....
    Node * type_tree = copy_tree(declr_node->son->son->brother->brother);

    return type_tree;
}

Node * get_type_tree_from_param_var_declr(Node * declr_node, Node * ident_node) {
    Node * type_tree = copy_tree(declr_node->son->son);

    return type_tree;
}

Node * get_type_tree_from_func_declr(Node * declr_node, Node * ident_node) {
    // return_type-param1_type-param2_type-param3_type....
    Node * type_tree = node_maker(copy_tree(declr_node->son->son->brother->brother), NULL, SEM_TYPE, 0);
    Node * type_tree_current = type_tree;
    Node * param_node = ident_node->brother->son;
    while (param_node != NULL) {
        Node * param_type = param_node->son->son;
        Node * param_node_type_holder_start = copy_tree(param_type);
        

        type_tree_current->brother = node_maker(param_node_type_holder_start, NULL, SEM_TYPE, 0);
        type_tree_current = type_tree_current->brother;

        param_node = param_node->brother;
    }

    return type_tree;
}

/*Node * get_type_tree_from_func_call(Node * ident_node) {
    // arg1_type-arg2type-arg3type...
    Node * param_node = ident_node->brother->son;
    Node * type_tree = node_maker(NULL, NULL, SEM_TYPE, 0);
    Node * type_tree_current = type_tree;

    if (param_node == NULL) {
        type_tree_current->son = node_maker(NULL, NULL, KW_VOID, 0);
    }else {
        while (param_node != NULL) {
            Node * param_return_type = NULL;
            Node * param_node_type = NULL;

            if (param_node->token.token_number == NT_EXP) {
                if (param_node->son->token.token_number == IDENT) {
                    if (symbol_finder_from_ident_node(param_node->son)->is_func == 1) {
                        param_return_type = symbol_finder_from_ident_node(param_node->son)->type_tree->son;
                    } else {
                        param_return_type = symbol_finder_from_ident_node(param_node->son)->type_tree;
                    }

                    param_node_type = param_return_type;
                } else {
                    if (param_node->son->token.token_number == NUM_INT) {
                        param_node_type = node_maker(NULL, NULL, KW_INT, 0);
                    } else if (param_node->son->token.token_number == NUM_LONG) {
                        param_node_type = node_maker(NULL, NULL, KW_LONG, 0);
                    }
                }
                
            } else if (param_node->token.token_number == NUM_INT) {
                param_node_type = node_maker(NULL, NULL, KW_INT, 0);
            } else if (param_node->token.token_number == NUM_LONG) {
                param_node_type = node_maker(NULL, NULL, KW_LONG, 0);
            } else {
                printf("잘못된 노드가 func call 인자 체킹에 들어왔습니다: <%d, %d>\n", param_node->token.token_number, param_node->token.token_value);
                exit(1);
            }
            
            

            type_tree_current->brother = node_maker(param_node_type, NULL, SEM_TYPE, 0);
            type_tree_current = type_tree_current->brother;
            param_node = param_node->brother;
        }

        type_tree_current = type_tree->brother;
        free(type_tree);
    }

    return type_tree_current;

}*/



int value_cut_typesize(int input, Node * type_tree) {
    if (type_tree->brother != NULL && (type_tree->brother->token.token_number == KW_INT || type_tree->brother->token.token_number == KW_LONG) && type_tree->brother->brother == NULL) {
        printf("인풋 값 %d를 32비트 사이즈로 자릅니다. 변환된 값: %d\n", input, (uint32_t)input);
        return (uint32_t)input;
    } else if (type_tree->brother != NULL && (type_tree->brother->token.token_number == KW_SHORT) && type_tree->brother->brother == NULL) {
        printf("인풋 값 %d를 16비트 사이즈로 자릅니다. 변환된 값: %d\n", input, (uint16_t)input);
        return (uint16_t)input;
    } else if (type_tree->brother != NULL && (type_tree->brother->token.token_number == KW_CHAR) && type_tree->brother->brother == NULL) {
        printf("인풋 값 %d를 16비트 사이즈로 자릅니다. 변환된 값: %d\n", input, (uint8_t)input);
        return (uint8_t)input;
    } else if (type_tree->token.token_number == KW_POINTER) {
        printf("인풋은 포인터 타입입니다. %d를 32비트 사이즈로 내보냅니다. 변환된 값: %d\n", input, (uint32_t)input);
        return (uint32_t)input;
    } else {
        printf("[경고] 잘못된 타입이 발생했을 수도 있습니다. value: %d\n", input);
        bin_tree_printer(type_tree);
        return input;
    }
}


void type_checking_binop(Node * node) {
            if (compare_tree(node->son->brother->son->son, node->son->brother->brother->son->son) != 1) {   // 경우 1
                if (node->son->brother->son->son->token.token_number == node->son->brother->brother->son->son->token.token_number) {    // 경우 2
                    if (type_rank_change(node->son->brother->son->son->brother->token.token_number, 0) > type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0)) {
                        Node * previous_exp = node->son->brother->brother;
                        Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->son->son->brother->token.token_number, 0), node->son->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                        previous_exp->brother = NULL;
                        node->son->brother->brother = exp;
                    } else if (type_rank_change(node->son->brother->son->son->brother->token.token_number, 0) < type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0)) {
                        Node * previous_exp = node->son->brother;
                        Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), node->son->brother->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                        previous_exp->brother = NULL;
                        node->son->brother = exp;
                    } /*else if (type_rank_change(node->son->brother->son->son->token.token_number, 0) < type_rank_change(KW_INT, 0) && type_rank_change(node->son->brother->brother->son->son->token.token_number, 0) < type_rank_change(KW_INT, 0)) {
                        Node * previous_exp = node->son->brother;
                        Node * cast = node_maker(node_maker(NULL, NULL, KW_INT, 0), previous_exp, NT_CAST, 0);
                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                        previous_exp->brother = NULL;
                        node->son->brother = exp;

                        previous_exp = node->son->brother->brother;
                        cast = node_maker(node_maker(NULL, NULL, KW_INT, 0), previous_exp, NT_CAST, 0);
                        exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                        previous_exp->brother = NULL;
                        node->son->brother->brother = exp;
                    }*/
                } else {  // 경우 3
                    if (node->son->brother->son->son->token.token_number == KW_UNSIGNED && (type_rank_change(node->son->brother->son->son->brother->token.token_number, 0) >= type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0))) {
                        Node * previous_exp = node->son->brother->brother;
                        Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->son->son->brother->token.token_number, 0), node->son->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                        previous_exp->brother = NULL;
                        node->son->brother->brother = exp;
                    } else if (node->son->brother->brother->son->son->token.token_number == KW_UNSIGNED && (type_rank_change(node->son->brother->son->son->brother->token.token_number, 0) <= type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0))) {
                        Node * previous_exp = node->son->brother;
                        Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), node->son->brother->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                        previous_exp->brother = NULL;
                        node->son->brother = exp;
                    } else {    // 경우 4
                        if (node->son->brother->son->son->token.token_number == KW_SIGNED && (type_size_calc(node->son->brother->son->son->brother) > type_size_calc(node->son->brother->brother->son->son->brother))) {
                            Node * previous_exp = node->son->brother->brother;
                            Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->son->son->brother->token.token_number, 0), node->son->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                            Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                            previous_exp->brother = NULL;
                            node->son->brother->brother = exp;
                        } else if (node->son->brother->brother->son->son->token.token_number == KW_SIGNED && (type_size_calc(node->son->brother->son->son->brother) < type_size_calc(node->son->brother->brother->son->son->brother))) {
                            Node * previous_exp = node->son->brother;
                            Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), node->son->brother->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                            Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                            previous_exp->brother = NULL;
                            node->son->brother = exp;
                        } else {    // 조건 5
                            if (node->son->brother->son->son->token.token_number == KW_SIGNED) {
                                Node * previous_exp = node->son->brother;
                                Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->son->son->brother->token.token_number, 0), KW_UNSIGNED, 0), previous_exp, NT_CAST, 0);
                                Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother = exp;
                                
                                previous_exp = node->son->brother->brother;
                                cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->son->son->brother->token.token_number, 0), KW_UNSIGNED, 0), previous_exp, NT_CAST, 0);
                                exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother->brother = exp;
                            } else if (node->son->brother->brother->son->son->token.token_number == KW_SIGNED) {
                                Node * previous_exp = node->son->brother;
                                Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), KW_UNSIGNED, 0), previous_exp, NT_CAST, 0);
                                Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother = exp;
                                
                                previous_exp = node->son->brother->brother;
                                cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), KW_UNSIGNED, 0), previous_exp, NT_CAST, 0);
                                exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother->brother = exp;
                            }
                        }
                    }
                }
            }
}


void init_type_checker(Node * type, Node * init_tree) {
    if (type->token.token_number == TYPE_ARRAY) {
        Node * init = init_tree->son;
        Node * init_type = type->son;
        int counting_init = 0;

        while (init != NULL) {
            counting_init++;
            if (init_type->token.token_number == TYPE_ARRAY) {
                if (init->token.token_number == NT_INIT) {
                    init_type_checker(init_type, init);
                } else if (init->son->brother->token.token_number == STR_CHAR) {
                    if ((init_type->son->brother == NULL || init_type->son->brother->token.token_number != KW_CHAR)) {
                        printf("오류: char array가 아닌 곳에 문자열을 선언하고 있습니다. 종료합니다.\n");
                        exit(1);
                    } else if (atoi(lexval_finder(init_type->token.token_value)) < strlen(lexval_finder(init->son->brother->token.token_value))) {
                        printf("오류: char array 크기보다 큰 문자열을 선언하고 있습니다. 종료합니다.\n");
                        exit(1);
                    }
                    

                } else {
                    printf("오류: 복합 초기화자가 와야 하는 자리에 단일 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }
            } else if (init_type->token.token_number == KW_STRUCT) {
                if (init->token.token_number == NT_INIT) init_type_checker(init_type, init);
                else if (compare_tree(init_type, init->son->son) == 0) {
                    printf("오류: 서로 다른 구조체 타입으로 초기화하고 존재합니다. 종료합니다.\n");
                    exit(1);
                } 
            } else {
                if (init->token.token_number == NT_EXP) {
                    if (compare_tree(init_type, init->son->son) == 0) {
                        if (is_number(init_type) && is_number(init->son->son)) {
                            Node * prev_init = node_maker(init->son, NULL, NT_EXP, 0);
                            prev_init->brother = NULL;
                            Node * cast_node = node_maker(copy_tree(init_type), prev_init, NT_CAST, 0);
                            init->son = cast_node;
                        } else if (init_type->token.token_number == KW_POINTER && (init->son->brother->token.token_number == NUM_INT || init->son->brother->token.token_number == NUM_LONG || init->son->brother->token.token_number == NUM_UINT || init->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(init->son->brother->token.token_value)) == 0) {
                            Node * prev_init = node_maker(init->son, NULL, NT_EXP, 0);
                            prev_init->brother = NULL;
                            Node * cast_node = node_maker(copy_tree(init_type), prev_init, NT_CAST, 0);
                            init->son = cast_node;
                        } else if ((init_type->token.token_number == KW_POINTER && init_type->son->token.token_number != KW_VOID) && (init->son->son->token.token_number == KW_POINTER && init->son->son->son->token.token_number == KW_VOID) || (init_type->token.token_number == KW_POINTER && init_type->son->token.token_number == KW_VOID) && (init->son->son->token.token_number == KW_POINTER && init->son->son->son->token.token_number != KW_VOID)) {
                            Node * prev_init = node_maker(init->son, NULL, NT_EXP, 0);
                            prev_init->brother = NULL;
                            Node * cast_node = node_maker(copy_tree(init_type), prev_init, NT_CAST, 0);
                            init->son = cast_node;
                        } else {
                            printf("오류: 포인터 타입에 잘못된 타입을 넣으려 시도 중입니다. 종료합니다.\n");
                            exit(1);
                        }
                        
                    }
                } else {
                    printf("오류: 단일 초기화자가 와야 하는 자리에 복합 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }
            }

            if (init->brother != NULL) init = init->brother;
            else break;
        }
        
        if (counting_init > atoi(lexval_finder(type->token.token_value))) {
            printf("오류: 배열이 받을 수 있는 초기화보다 많은 init으로 초기화를 시도하고 있습니다. 종료합니다.\n");
            exit(1);
        } else {
            while (counting_init != atoi(lexval_finder(type->token.token_value))) {

                if (init_type->token.token_number == TYPE_ARRAY || init_type->token.token_number == KW_STRUCT) {
                    if (counting_init == 0) {
                        init_tree->son = node_maker(NULL, NULL, NT_INIT, 0);
                        init_type_checker(init_type, init_tree->son);
                    } else {
                        init->brother = node_maker(NULL, NULL, NT_INIT, 0);
                        init_type_checker(init_type, init->brother);
                    }
                    
                } else {
                    Node * zero_num;
                    if (init_type->token.token_number == KW_SIGNED) {
                        if (init_type->brother->token.token_number == KW_INT) {
                            zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_LONG) {
                            zero_num = node_maker(NULL, NULL, NUM_LONG, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_SHORT) {
                            zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_CHAR) {
                            zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        }
                    } else if (init_type->token.token_number == KW_UNSIGNED) {
                        if (init_type->brother->token.token_number == KW_INT) {
                            zero_num = node_maker(NULL, NULL, NUM_UINT, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_LONG) {
                            zero_num = node_maker(NULL, NULL, NUM_ULONG, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_SHORT) {
                            zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_CHAR) {
                            zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        }
                    } else if (init_type->token.token_number == KW_POINTER) {
                        zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    } else if (init_type->brother->token.token_number == KW_CHAR) {
                        zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    }

                    if (counting_init == 0) init_tree->son = node_maker(node_maker(copy_tree(init_type), zero_num, SEM_TYPE, 0), NULL, NT_EXP, 0);
                    else init->brother = node_maker(node_maker(copy_tree(init_type), zero_num, SEM_TYPE, 0), NULL, NT_EXP, 0);
                }
                if (counting_init == 0) init = init_tree->son;
                else init = init->brother;
                counting_init++;
                
            }
        }


    } else if (type->token.token_number == KW_STRUCT) {
        Str_mem_info * member = struct_finder_from_struct_id(type->token.token_value)->members;
        Node * init = init_tree->son;
        Node * prev_init;
        int counting_init = 0;

        while (init != NULL) {
            if (member == NULL) {
                printf("오류: 구조체의 멤버보다 많은 초기화자로 초기화를 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }

            counting_init++;

            if (member->type_tree->token.token_number == TYPE_ARRAY) {
                if (init->token.token_number == NT_INIT) {
                    init_type_checker(member->type_tree, init);
                } else if (init->son->brother->token.token_number == STR_CHAR) {
                    if ((member->type_tree->son->brother == NULL || member->type_tree->son->brother->token.token_number != KW_CHAR)) {
                        printf("오류: char array가 아닌 곳에 문자열을 선언하고 있습니다. 종료합니다.\n");
                        exit(1);
                    } else if (atoi(lexval_finder(member->type_tree->token.token_value)) < strlen(lexval_finder(init->son->brother->token.token_value))) {
                        printf("오류: char array 크기보다 큰 문자열을 선언하고 있습니다. 종료합니다.\n");
                        exit(1);
                    }
                } else {
                    printf("오류: 복합 초기화자가 와야 하는 자리에 단일 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }

            } else if (member->type_tree->token.token_number == KW_STRUCT) {
                if (init->token.token_number == NT_INIT) init_type_checker(member->type_tree, init);
                else if (compare_tree(member->type_tree, init->son->son) == 0) {
                    printf("오류: 서로 다른 구조체 타입으로 초기화하고 존재합니다. 종료합니다.\n");
                    exit(1);
                } 
            } else {
                if (init->token.token_number == NT_EXP) {
                    if (compare_tree(member->type_tree, init->son->son) == 0) {
                        if (is_number(member->type_tree) && is_number(init->son->son)) {
                            Node * prev_init = node_maker(init->son, NULL, NT_EXP, 0);
                            prev_init->brother = NULL;
                            Node * cast_node = node_maker(copy_tree(member->type_tree), prev_init, NT_CAST, 0);
                            init->son = cast_node;
                        } else if (member->type_tree->token.token_number == KW_POINTER && (init->son->brother->token.token_number == NUM_INT || init->son->brother->token.token_number == NUM_LONG || init->son->brother->token.token_number == NUM_UINT || init->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(init->son->brother->token.token_value)) == 0) {
                            Node * prev_init = node_maker(init->son, NULL, NT_EXP, 0);
                            prev_init->brother = NULL;
                            Node * cast_node = node_maker(copy_tree(member->type_tree), prev_init, NT_CAST, 0);
                            init->son = cast_node;
                        } else if ((member->type_tree->token.token_number == KW_POINTER && member->type_tree->son->token.token_number != KW_VOID) && (init->son->son->token.token_number == KW_POINTER && init->son->son->son->token.token_number == KW_VOID) || (member->type_tree->token.token_number == KW_POINTER && member->type_tree->son->token.token_number == KW_VOID) && (init->son->son->token.token_number == KW_POINTER && init->son->son->son->token.token_number != KW_VOID)) {
                            Node * prev_init = node_maker(init->son, NULL, NT_EXP, 0);
                            prev_init->brother = NULL;
                            Node * cast_node = node_maker(copy_tree(member->type_tree), prev_init, NT_CAST, 0);
                            init->son = cast_node;
                        } else {
                            printf("오류: 포인터 타입에 잘못된 타입을 넣으려 시도 중입니다. 종료합니다.\n");
                            exit(1);
                        }
                        
                    }
                } else {
                    printf("오류: 단일 초기화자가 와야 하는 자리에 복합 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }
            }

            prev_init = init;
            init = init->brother;
            member = member->next_mem;
        }

        while (member != NULL) {
            if (member->type_tree->token.token_number == TYPE_ARRAY || member->type_tree->token.token_number == KW_STRUCT) {
                if (counting_init == 0) {
                    init_tree->son = node_maker(NULL, NULL, NT_INIT, 0);
                    init_type_checker(member->type_tree, init_tree->son);
                } else {
                    prev_init->brother = node_maker(NULL, NULL, NT_INIT, 0);
                    init_type_checker(member->type_tree, prev_init->brother);
                }
                    
            } else {
                Node * zero_num;
                if (member->type_tree->token.token_number == KW_SIGNED) {
                    if (member->type_tree->brother->token.token_number == KW_INT) {
                        zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    } else if (member->type_tree->brother->token.token_number == KW_LONG) {
                        zero_num = node_maker(NULL, NULL, NUM_LONG, lexval_manager("0"));
                    } else if (member->type_tree->brother->token.token_number == KW_SHORT) {
                        zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    } else if (member->type_tree->brother->token.token_number == KW_CHAR) {
                        zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    }
                } else if (member->type_tree->token.token_number == KW_UNSIGNED) {
                    if (member->type_tree->brother->token.token_number == KW_INT) {
                        zero_num = node_maker(NULL, NULL, NUM_UINT, lexval_manager("0"));
                    } else if (member->type_tree->brother->token.token_number == KW_LONG) {
                        zero_num = node_maker(NULL, NULL, NUM_ULONG, lexval_manager("0"));
                    } else if (member->type_tree->brother->token.token_number == KW_SHORT) {
                        zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    } else if (member->type_tree->brother->token.token_number == KW_CHAR) {
                        zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    }
                } else if (member->type_tree->token.token_number == KW_POINTER) {
                    zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                } else if (member->type_tree->brother->token.token_number == KW_CHAR) {
                    zero_num = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                }

                if (counting_init == 0) init_tree->son = node_maker(node_maker(copy_tree(member->type_tree), zero_num, SEM_TYPE, 0), NULL, NT_EXP, 0);
                else prev_init->brother = node_maker(node_maker(copy_tree(member->type_tree), zero_num, SEM_TYPE, 0), NULL, NT_EXP, 0);
            }
            

            if (counting_init == 0) prev_init = init_tree->son;
            else prev_init = prev_init->brother;
            counting_init++;
            member = member->next_mem;
        }
    }

    if(init_tree->token.token_number == NT_INIT) {
        init_tree->son = node_maker(copy_tree(type), init_tree->son, SEM_TYPE, 0);
    }
}

Node * static_init_type_checker(Node * type, Node * init_tree) {
    if (type->token.token_number == TYPE_ARRAY) {
        Node * init = init_tree->son;
        Node * init_type = type->son;
        Node * result_tree = node_maker(NULL, NULL, NT_INIT, 0);
        Node * current_result_tree = result_tree;
        int counting_init = 0;

        while (init != NULL) {
            counting_init++;
            if (init_type->token.token_number == TYPE_ARRAY) {

                if ((init_type->token.token_number == TYPE_ARRAY && init_type->son->brother != NULL && init_type->son->brother->token.token_number == KW_CHAR) && (init->token.token_number == NT_EXP && init->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열인 경우. 문자열을 ascii 배열로 바꾼다.
                    char * string = lexval_finder(init->son->token.token_value);
                    Node * new_init = string_to_init(string);
                                    
                    tree_malloc_cleaner(init->son);
                    init->son = new_init->son;
                    init->token.token_number = new_init->token.token_number;
                    init->token.token_value = new_init->token.token_value;

                    free(new_init);
                } 

                if (init->token.token_number == NT_INIT) {
                    current_result_tree->brother = static_init_type_checker(init_type, init);
                } else {
                    printf("오류: 복합 초기화자가 와야 하는 자리에 단일 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }
            } else if (init_type->token.token_number == KW_STRUCT) {
                if (init->token.token_number == NT_INIT) {
                    current_result_tree->brother = static_init_type_checker(init_type, init);
                } else {
                    printf("오류: 복합 초기화자가 와야 하는 자리에 단일 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }
            } else {
                if (init->token.token_number == NUM_INT || init->token.token_number == NUM_UINT || init->token.token_number == NUM_LONG || init->token.token_number == NUM_ULONG) {
                    if(init_type->token.token_number == KW_POINTER && atoi(lexval_finder(init->token.token_value)) != 0) {
                        printf("오류: 포인터에 널 포인트 초기값이 아닌 정수를 대입하려 시도하고 있습니다. 종료합니다.\n");
                        exit(1);
                    }
                    
                    char cut_val[12];
                    snprintf(cut_val, sizeof(cut_val), "%d", value_cut_typesize(atoi(lexval_finder(init->token.token_value)), init_type));
                    int cut_val_lex = lexval_manager(cut_val);

                    if (init_type->token.token_number == KW_SIGNED) {
                        if (init_type->brother->token.token_number == KW_INT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        } else if (init_type->brother->token.token_number == KW_LONG) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_LONG, cut_val_lex);
                        } else if (init_type->brother->token.token_number == KW_SHORT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        } else if (init_type->brother->token.token_number == KW_CHAR) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        }
                    } else if (init_type->token.token_number == KW_UNSIGNED) {
                        if (init_type->brother->token.token_number == KW_INT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_UINT, cut_val_lex);
                        } else if (init_type->brother->token.token_number == KW_LONG) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_ULONG, cut_val_lex);
                        } else if (init_type->brother->token.token_number == KW_SHORT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        } else if (init_type->brother->token.token_number == KW_CHAR) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        }
                    } else if (init_type->token.token_number == KW_POINTER) {
                        current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                    } else if (init_type->brother->token.token_number == KW_CHAR) {
                        current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                    }
                } else if ((init_type->token.token_number == KW_POINTER && init_type->son->token.token_number == KW_NOSIGN && init_type->son->brother->token.token_number == KW_CHAR) && (init->token.token_number == NT_EXP && init->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열이며 char 포인터에 넣는 경우. 문자열을 ascii 배열로 바꾼다.
                    char * string = lexval_finder(init->son->token.token_value);
                    Symbol_info * str_symbol = string_to_symbol(string);
                    current_result_tree->brother = node_maker(NULL, NULL, SEM_SYMBOL, str_symbol->id);
                } else {
                    printf("오류: 단일 초기화자가 와야 하는 자리에 잘못된 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }
            }
            
            current_result_tree = current_result_tree->brother;

            if (init->brother != NULL) {
                init = init->brother;
            } else break;
        }
        
        if (counting_init > atoi(lexval_finder(type->token.token_value))) {
            printf("오류: 배열이 받을 수 있는 초기화보다 많은 init으로 초기화를 시도하고 있습니다. 종료합니다.\n");
            exit(1);
        } else {
            while (counting_init != atoi(lexval_finder(type->token.token_value))) {

                if (init_type->token.token_number == TYPE_ARRAY || init_type->token.token_number == KW_STRUCT) {
                    Node * empty_init = node_maker(NULL, NULL, NT_INIT, 0);
                    current_result_tree->brother = static_init_type_checker(init_type, empty_init);
                    free(empty_init);
                    
                } else {
                    if (init_type->token.token_number == KW_SIGNED) {
                        if (init_type->brother->token.token_number == KW_INT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_LONG) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_LONG, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_SHORT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_CHAR) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        }
                    } else if (init_type->token.token_number == KW_UNSIGNED) {
                        if (init_type->brother->token.token_number == KW_INT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_UINT, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_LONG) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_ULONG, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_SHORT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        } else if (init_type->brother->token.token_number == KW_CHAR) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        }
                    } else if (init_type->token.token_number == KW_POINTER) {
                        current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    } else if (init_type->brother->token.token_number == KW_CHAR) {
                        current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    }

                }
                
                counting_init++;
                current_result_tree = current_result_tree->brother;
            }
        }

        Node * n = node_maker(result_tree->brother, NULL, NT_INIT, 0);
        free(result_tree);
        return n;

    } else if (type->token.token_number == KW_STRUCT) {
        Node * init = init_tree->son;
        Str_mem_info * member = struct_finder_from_struct_id(type->token.token_value)->members;
        Node * result_tree = node_maker(NULL, NULL, NT_INIT, 0);
        Node * current_result_tree = result_tree;
        int counting_init = 0;

        while (init != NULL) {
            if (member == NULL) {
                printf("오류: 구조체의 멤버보다 많은 초기화자로 초기화를 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }

            counting_init++;
            if (member->type_tree->token.token_number == TYPE_ARRAY) {

                if ((member->type_tree->token.token_number == TYPE_ARRAY && member->type_tree->son->brother != NULL && member->type_tree->son->brother->token.token_number == KW_CHAR) && (init->token.token_number == NT_EXP && init->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열인 경우. 문자열을 ascii 배열로 바꾼다.
                    char * string = lexval_finder(init->son->token.token_value);
                    Node * new_init = string_to_init(string);
                                    
                    tree_malloc_cleaner(init->son);
                    init->son = new_init->son;
                    init->token.token_number = new_init->token.token_number;
                    init->token.token_value = new_init->token.token_value;

                    free(new_init);
                } 

                if (init->token.token_number == NT_INIT) {
                    current_result_tree->brother = static_init_type_checker(member->type_tree, init);
                } else {
                    printf("오류: 복합 초기화자가 와야 하는 자리에 단일 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }
            } else if (member->type_tree->token.token_number == KW_STRUCT) {
                if (init->token.token_number == NT_INIT) {
                    current_result_tree->brother = static_init_type_checker(member->type_tree, init);
                } else {
                    printf("오류: 복합 초기화자가 와야 하는 자리에 단일 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }
            } else {
                if (init->token.token_number == NUM_INT || init->token.token_number == NUM_UINT || init->token.token_number == NUM_LONG || init->token.token_number == NUM_ULONG) {
                    if(member->type_tree->token.token_number == KW_POINTER && atoi(lexval_finder(init->token.token_value)) != 0) {
                        printf("오류: 포인터에 널 포인트 초기값이 아닌 정수를 대입하려 시도하고 있습니다. 종료합니다.\n");
                        exit(1);
                    }
                    
                    char cut_val[12];
                    snprintf(cut_val, sizeof(cut_val), "%d", value_cut_typesize(atoi(lexval_finder(init->token.token_value)), member->type_tree));
                    int cut_val_lex = lexval_manager(cut_val);

                    if (member->type_tree->token.token_number == KW_SIGNED) {
                        if (member->type_tree->brother->token.token_number == KW_INT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        } else if (member->type_tree->brother->token.token_number == KW_LONG) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_LONG, cut_val_lex);
                        } else if (member->type_tree->brother->token.token_number == KW_SHORT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        } else if (member->type_tree->brother->token.token_number == KW_CHAR) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        }
                    } else if (member->type_tree->token.token_number == KW_UNSIGNED) {
                        if (member->type_tree->brother->token.token_number == KW_INT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_UINT, cut_val_lex);
                        } else if (member->type_tree->brother->token.token_number == KW_LONG) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_ULONG, cut_val_lex);
                        } else if (member->type_tree->brother->token.token_number == KW_SHORT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        } else if (member->type_tree->brother->token.token_number == KW_CHAR) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                        }
                    } else if (member->type_tree->token.token_number == KW_POINTER) {
                        current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                    } else if (member->type_tree->brother->token.token_number == KW_CHAR) {
                        current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, cut_val_lex);
                    }
                } else if ((member->type_tree->token.token_number == KW_POINTER && member->type_tree->son->token.token_number == KW_NOSIGN && member->type_tree->son->brother->token.token_number == KW_CHAR) && (init->token.token_number == NT_EXP && init->son->token.token_number == STR_CHAR)) {    // 초기값이 문자열이며 char 포인터에 넣는 경우. 문자열을 ascii 배열로 바꾼다.
                    char * string = lexval_finder(init->son->token.token_value);
                    Symbol_info * str_symbol = string_to_symbol(string);
                    current_result_tree->brother = node_maker(NULL, NULL, SEM_SYMBOL, str_symbol->id);
                } else {
                    printf("오류: 단일 초기화자가 와야 하는 자리에 잘못된 초기화자가 존재합니다. 종료합니다.\n");
                    exit(1);
                }
            }
            
            current_result_tree = current_result_tree->brother;

            if (init->brother != NULL && member->next_mem != NULL) {
                init = init->brother;
                member = member->next_mem;
            } else break;
        }
        
            while (member != NULL) {

                if (member->type_tree->token.token_number == TYPE_ARRAY || member->type_tree->token.token_number == KW_STRUCT) {
                    Node * empty_init = node_maker(NULL, NULL, NT_INIT, 0);
                    current_result_tree->brother = static_init_type_checker(member->type_tree, empty_init);
                    free(empty_init);
                    
                } else {
                    if (member->type_tree->token.token_number == KW_SIGNED) {
                        if (member->type_tree->brother->token.token_number == KW_INT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        } else if (member->type_tree->brother->token.token_number == KW_LONG) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_LONG, lexval_manager("0"));
                        } else if (member->type_tree->brother->token.token_number == KW_SHORT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        } else if (member->type_tree->brother->token.token_number == KW_CHAR) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        }
                    } else if (member->type_tree->token.token_number == KW_UNSIGNED) {
                        if (member->type_tree->brother->token.token_number == KW_INT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_UINT, lexval_manager("0"));
                        } else if (member->type_tree->brother->token.token_number == KW_LONG) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_ULONG, lexval_manager("0"));
                        } else if (member->type_tree->brother->token.token_number == KW_SHORT) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        } else if (member->type_tree->brother->token.token_number == KW_CHAR) {
                            current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                        }
                    } else if (member->type_tree->token.token_number == KW_POINTER) {
                        current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    } else if (member->type_tree->brother->token.token_number == KW_CHAR) {
                        current_result_tree->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager("0"));
                    }

                }
                
                counting_init++;
                current_result_tree = current_result_tree->brother;
                member = member->next_mem;
            }
        

        Node * n = node_maker(result_tree->brother, NULL, NT_INIT, 0);
        free(result_tree);
        return n;
    }
}

Node * int_promotion (Node * input) {
    if (type_rank_change(input->son->son->brother->token.token_number, 0) < type_rank_change(KW_INT, 0)) {
        Node * previous_exp = input;
        Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_SIGNED, 0), previous_exp, NT_CAST, 0);
        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
        previous_exp->brother = NULL;
        return exp;
    }
    else return input;
}

void string_arr_to_pointer_checker(Node * type, Node * right_tree) {
    if (type->token.token_number == TYPE_ARRAY) {
        if (type->son->token.token_number == TYPE_ARRAY || type->son->token.token_number == KW_STRUCT) {
            Node * rt_son = right_tree->son;
            while (rt_son != NULL) {
                string_arr_to_pointer_checker(type->son, rt_son);
                rt_son = rt_son->brother;
            }
        } else if (type->son->brother != NULL && type->son->brother->token.token_number == KW_CHAR && right_tree->token.token_number == NT_EXP && right_tree->son->token.token_number == STR_CHAR) {
            char * string = lexval_finder(right_tree->son->token.token_value);
            Node * new_init = string_to_init(string);
                                
            tree_malloc_cleaner(right_tree->son);
            right_tree->son = new_init->son;
            right_tree->token.token_number = new_init->token.token_number;
            right_tree->token.token_value = new_init->token.token_value;

            free(new_init);
        }
    } else if (type->token.token_number == KW_STRUCT && right_tree->token.token_number == NT_INIT) {
        Str_mem_info * member = struct_finder_from_struct_id(type->token.token_value)->members;
        Node * rt_son = right_tree->son;
        while (member != NULL && rt_son != NULL) {
            Node * member_type = member->type_tree;
            if (member_type->token.token_number == TYPE_ARRAY || member_type->token.token_number == KW_STRUCT) {
                string_arr_to_pointer_checker(member_type, rt_son);
            } 

            member = member->next_mem;
            rt_son = rt_son->brother;
        }
    }
}

Node * string_to_init(char * string_in) {
    char * string = strdup(string_in);
    Node * init = node_maker(NULL, NULL, NT_INIT, 0);
    Node * cur_init = init;
    for (int i = 0; string[i] != '\0'; i++) {
        unsigned char ith_ascii = string[i];
        char str[4];
        snprintf(str, sizeof(str), "%d", ith_ascii);
    
        cur_init->brother = node_maker(NULL, NULL, NUM_INT, lexval_manager(str));
        cur_init = cur_init->brother;
    }
    init->son = init->brother;
    init->brother = NULL;

    free(string);
    return init;
}

Symbol_info * string_to_symbol(char * string_in) {
    char * string = strdup(string_in);
    Symbol_info * str_symbol = malloc(sizeof(Symbol_info));
    Node * init = string_to_init(string);
    str_symbol->name = lexval_manager(".string_data_symbol");
    str_symbol->id = symbol_id_count++;
    char str_size[12];
    snprintf(str_size, sizeof(str_size), "%d", (int)strlen(string) + 1);
    str_symbol->type_tree = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_CHAR, 0), KW_NOSIGN, 0), NULL, TYPE_ARRAY, lexval_manager(str_size));
    str_symbol->size = type_tree_size(str_symbol->type_tree);               // 위의 while문에서 typetree 만드는 함수도 만들어 호출하면 좋을것 같음.
    str_symbol->location.type = 0;
    str_symbol->location.location = 0;
    str_symbol->is_func = 0;
    str_symbol->having_body = 0;
    str_symbol->is_linkage = 0;
    str_symbol->is_global = 0;
    str_symbol->init_option = 1;
    str_symbol->init_value = 0;
    str_symbol->init_val_list = static_init_type_checker(str_symbol->type_tree, init);
    tree_malloc_cleaner(init);

    symbol_add(str_symbol, SYMBOL_TABLE_STACK_TOP);

    free(string);
    return str_symbol;
}

int is_scalar(Node * type) {
    int type_number = type->token.token_number;
    switch (type_number) {
        case (KW_SIGNED): case (KW_UNSIGNED): case (KW_NOSIGN): case (KW_POINTER): return 1;
        case (KW_VOID): case (TYPE_ARRAY): case (TYPE_FUNC): case (KW_STRUCT): return 0;
        default: return 0;
    }
}

int is_number(Node * type) {
    int type_number = type->token.token_number;
    switch (type_number) {
        case (KW_SIGNED): case (KW_UNSIGNED): case (KW_NOSIGN): return 1;
        case (KW_VOID): case (TYPE_ARRAY): case (TYPE_FUNC): case (KW_STRUCT): return 0;
        default: return 0;
    }
}

int is_lvalue(Node * node) {
    if ((node->token.token_number == SEM_SYMBOL && symbol_finder_from_symbol_id(node->token.token_value)->is_func == 0)) return 1;
    else if (node->token.token_number == OP_DEREFER) return 1;
    else if (node->token.token_number == NT_ARRAY_EXP) return 1;
    else if (node->token.token_number == STR_CHAR) return 1;
    else if (node->token.token_number == NT_ARROW) return 1;
    else if (node->token.token_number == NT_DOT) return is_lvalue(node->brother->son->brother);
    else return 0;
}

int is_modifiable_lvalue(Node * node) {
    if (is_lvalue(node) == 0) return 0;
    else if (node->token.token_number == STR_CHAR) return 0;
    else return 1;
}

void array_size_validate(Node * node) {
    switch (node->token.token_number) {
        case (TYPE_ARRAY): {
            if (type_tree_size(node) != 0) array_size_validate(node->son);
            else {
                printf("오류: type size가 존재하지 않는 불완전 타입 배열을 사용하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            break;
        }

        case (KW_POINTER): array_size_validate(node->son); break;
        case (TYPE_FUNC): array_size_validate(node->son); break;
        default: return;
    }
}

void postfix_placing_correcter(Node * node) {
    if (node->brother != NULL && (node->brother->token.token_number == OP_POST_INCRE || node->brother->token.token_number == OP_POST_DECRE)) {
        node_token_changer(node, node->brother);
        node_son_changer(node, node->brother);
    }
}










/* *******************************************
**********************************************
**********************************************
***********                        ***********
***********    IDENT SYMBOLIZER    ***********
***********                        ***********
**********************************************
**********************************************
******************************************* */

void ident_symbolizer(Node * node) {
    printf("Ident_Symbolizer Start: Node <%d, %d>\n", node->token.token_number, node->token.token_value);

    // *** IN ***
    if (node->token.token_number == NT_EXP) {   // 무의미한 중복 NT_EXP 제거.
        while (node->son->token.token_number == NT_EXP && node->son->brother == NULL) {
            Node * empty_exp = node->son;
            node->son = node->son->son;
            free(empty_exp);
        }
    }

    if (node->token.token_number == NT_BLOCK) {
        push();

    } else if (node->token.token_number == NT_VAR_DECLR) {    // NT_VAR_DECLR 구조: <DECLR>->
        if (node->son->son->brother->brother->token.token_number == KW_VOID) {
            printf("오류: void 타입의 변수를 선언하려 시도하고 있습니다. 종료합니다.\n");
            exit(1);
        }
        if (node->son->son->brother->brother->token.token_number == KW_STRUCT && type_tree_size(node->son->son->brother->brother) == 0) {   // 변수의 타입이 크기 0인 구조체인 경우
            if (node->son->brother->brother->son != NULL || node->son->son->brother->token.token_value == 0) {
                printf("오류: 크기가 0인 구조체 타입의 변수를 타입의 변수를 선언하거나, local로 정의하려 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
        }

        array_size_validate(node->son->son->brother->brother); 

        int symbol_id = symbol_maker(node);
        Node * ident_node = node->son;

        while (ident_node->token.token_number != IDENT) {
            ident_node = get_brother(ident_node);
        }

        if ((ident_node->brother->son != NULL) && !(symbol_finder_from_symbol_id(symbol_id)->init_option == 1 || symbol_finder_from_symbol_id(symbol_id)->init_option == 2)) {    // 변수 선언 후 초기화하는 경우.
            Node * exp;
            Node * assign;
            Node * symbol;
            Node * right_val;
            Node * type_cleaner;
            
            right_val = ident_node->brother->son->brother;
            symbol = node_maker(node_maker(NULL, NULL, SEM_SYMBOL, symbol_id), right_val, NT_EXP, 1);
            assign = node_maker(NULL, symbol, OP_DECLR, 0);
            exp = node_maker(assign, NULL, NT_EXP, 0);
            // declr_to_content = node_maker(exp, node->brother, NT_CONTENT, 0);
            string_arr_to_pointer_checker(symbol_finder_from_symbol_id(symbol_id)->type_tree, right_val);
            /*if (right_val->token.token_number == NT_EXP && right_val->son->token.token_number == STR_CHAR && symbol_finder_from_symbol_id(symbol_id)->type_tree->token.token_number == TYPE_ARRAY) right_val->token.token_value = 1;
            Node * type = symbol_finder_from_symbol_id(symbol_id)->type_tree;
            Node * right_tree = right_val->son;
            while (type != NULL) {
                if (type->son != NULL && type->son->token.token_number == TYPE_ARRAY) {
                    e`
                } else if (type->token.token_number == )
            }*/

            free(ident_node->brother->son);
            free(ident_node->brother);

            type_cleaner = node->son;
            tree_malloc_cleaner(type_cleaner->son);
            free(type_cleaner);
            free(ident_node);

            node->son = exp;
            node->token.token_number = NT_CONTENT;

            bin_tree_printer(node);
        } else {        // 변수 선언만 하는 경우. 심볼 등록만 하고 라인을 삭제한다.
            Node * type_cleaner;
            
            type_cleaner = node->son;
            tree_malloc_cleaner(type_cleaner->son);
            free(type_cleaner);

            tree_malloc_cleaner(ident_node->brother);
            free(ident_node);

            if (node->brother != NULL) {
                Node * node_brother = node->brother;
                node->son = node_brother->son;
                node->brother = node_brother->brother;
                node->token = node_brother->token;
                free (node_brother);        // brother를 node 자리에 당겨왔으므로 다시 함수호출해 brother였던 노드를 처리한다.
                                            // 윗줄의 함수호출 수행을 통해, 노드의 son과 brother가 전부 처리 완료된 후 이 라인으로 돌아온다. (parent까지 순회하며 처리하지는 않는다.)
                ident_symbolizer(node);     // 따라서 여기서 리턴하여 son과 brother의 함수호출을 다시 중복 수행하지 않도록 한다.
            } else {
                node->son = NULL;
                node->brother = NULL;
                node->token.token_number = NT_CONTENT;
                node->token.token_value = 0;
            }

            return;
        }
            

    } else if (node->token.token_number == NT_FUNC_DECLR) {    
        if (func_depth != 0 && node->son->son->token.token_value == 1) {
            printf("ERROR: 블록 스코프에서 static 함수를 선언하고 있습니다. 종료합니다.\n");
            exit(1);
        }

        Node * ident_node = node->son;
        while (ident_node->token.token_number != IDENT) {
            ident_node = get_brother(ident_node);
        }
        Node * param_node = ident_node->brother->son;

        // 매개변수에 있는 배열에 대해 완전타입 검사.
        array_size_validate(node->son->son->brother->brother); 
        while (param_node != NULL && param_node->token.token_number == NT_PARAM && param_node->son->son->token.token_number != KW_NOPARAM) {
            array_size_validate(param_node->son->son); 
            param_node = param_node->brother;
        }

        // 함수 심볼 만들기
        int symbol_id = symbol_maker(node);
        func_depth++;

        
        ident_node->token.token_number = SEM_SYMBOL;
        ident_node->token.token_value = symbol_id;

        push();

        param_node = ident_node->brother->son;
        while (param_node != NULL && param_node->token.token_number == NT_PARAM && param_node->son->son->token.token_number != KW_NOPARAM) {
            if (param_node->son->son->token.token_number == KW_VOID) {
                printf("오류: void 타입의 매개변수를 선언하려 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            if (param_node->son->son->token.token_number == KW_STRUCT && type_tree_size(param_node->son->son) == 0 && node->son->brother->brother->brother != NULL) {
                printf("오류: 사이즈가 0인 구조체 매개변수를 가진 함수를 선언하려 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            int param_node_id = symbol_maker(param_node);

            tree_malloc_cleaner(param_node->son);

            param_node->son = node_maker(NULL, NULL, SEM_SYMBOL, param_node_id);
            param_node = param_node->brother;
        }

        if (node->son->brother->brother->brother != NULL) {     // 정의가 있는 함수에서만 현재 함수 타입을 기록해, 리턴 타입을 함수에 맞추도록 한다.
            current_func_typetree = node->son->son->brother->brother->son;
        }
            

    } else if (node->token.token_number == IDENT) {
        int symbol_id = symbol_finder_from_ident_node(node)->id;

        node->token.token_number = SEM_SYMBOL;
        node->token.token_value = symbol_id;
        
    } else if (node->token.token_number == OP_ADDROF) {
        node->brother->token.token_value = 1;   // 이 하위 exp가 배열이라면 자동 변환 하지 않도록 하는 메모값.
                                            // 만약 이후 exp의 token value가 다른곳에서도 쓰이게 된다면, 해당 exp가 배열인지 확인 후 value값 세팅하도록 로직을 추가해야 함.
    } else if (node->token.token_number == KW_SIZEOF) {
        node->brother->token.token_value = 1;   // 이 하위 exp가 배열이라면 자동 변환 하지 않도록 하는 메모값.

    } else if (node->token.token_number == STR_CHAR) {     // static에 들어가지 않고, 배열에 대입하지 않는 문자열의 경우. 배열로 변환해 심볼에 등록 후 문자열 자리에 심볼을 넣어 가리키도록 만든다.
        Symbol_info * str_symbol = string_to_symbol(lexval_finder(node->token.token_value));
        node->token.token_number = SEM_SYMBOL;
        node->token.token_value = str_symbol->id;

    // postfix가 나열된 형태면 if문 진입
    } else if (node->son != NULL && node->son->brother != NULL && (node->son->brother->token.token_number == NT_ARRAY_EXP || node->son->brother->token.token_number == NT_ARG_LIST || node->son->brother->token.token_number == OP_POST_INCRE || node->son->brother->token.token_number == OP_POST_DECRE || node->son->brother->token.token_number == NT_DOT || node->son->brother->token.token_number == NT_ARROW)) {
        // ident/string이고 피연산자가 하나뿐이며 함수 호출이 아닌 경우(post_incre/decre인 경우)
        if ((node->son->token.token_number == IDENT || node->son->token.token_number == STR_CHAR) && node->son->brother->token.token_number != NT_ARG_LIST && node->son->brother->brother == NULL) {
            Node * ident_exp = node_maker(node->son, node->son->brother, NT_EXP, 0);
            node->son->brother = NULL;
            node->son = ident_exp;

        // 그 외의 경우
        } else {
            // 나열된 postfix가 두개 이상 남은 경우 계속 중첩시키는 루프.
            while (node->son->brother != NULL && node->son->brother->brother != NULL) {
                Node * prev_content = node->son;
                node->son = node_maker(prev_content, NULL, NT_EXP, 0);
                node->son->brother = prev_content->brother->brother;

                node->son->son->brother->brother = NULL;
            }
        }
        

        postfix_placing_correcter(node->son);
        
    }




    // *** CALL SON ***
    if (node->son != NULL) {
        ident_symbolizer(node->son);
    }







    // *** OUT ***
    // block 범위는 node 안쪽이고, node의 brother는 범위 바깥이므로, call brother 이전에 pop을 수행해야 한다.
    if (node->token.token_number == NT_BLOCK) {
        pop();

    } else if (node->token.token_number == NUM_INT || node->token.token_number == NUM_LONG || node->token.token_number == NUM_UINT || node->token.token_number == NUM_ULONG) {
        Node * type = node_maker(NULL, NULL, SEM_TYPE, 0);
        if (node->token.token_number == NUM_INT) {
            type->son = node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_SIGNED, 0);
        } else if (node->token.token_number == NUM_LONG) {
            type->son = node_maker(NULL, node_maker(NULL, NULL, KW_LONG, 0), KW_SIGNED, 0);
        } else if (node->token.token_number == NUM_UINT) {
            type->son = node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_UNSIGNED, 0);
        } else if (node->token.token_number == NUM_ULONG) {
            type->son = node_maker(NULL, node_maker(NULL, NULL, KW_LONG, 0), KW_UNSIGNED, 0);
        }
        
        Node * num = node_maker(NULL, NULL, node->token.token_number, node->token.token_value);
        
        node->son = type;
        node->token.token_number = NT_EXP;
        node->token.token_value = 0;

        type->brother = num;

    } else if (node->token.token_number == NT_EXP) {
        if ((node->son->token.token_number >= OP_ASSIGN && node->son->token.token_number <= OP_ASREQ) && !(is_modifiable_lvalue(node->son->brother->son->brother))) {
            printf("ERROR: Modifiable lvalue가 아닌 토큰 <%d, %d>에 값 대입중. 종료합니다.\n", node->son->brother->token.token_number, node->son->brother->token.token_value);
            exit(1);   // Modifiable lvalue가 아닌 토큰에 값 대입중. 잘못된 표현식이므로 오류.
        }

        // NT_EXP에 타입 붙이기.
        if (node->son->token.token_number == SEM_SYMBOL) {
            Node * symbol = node_maker(node->son->son, node->son->brother, node->son->token.token_number, node->son->token.token_value);
            if (symbol_finder_from_symbol_id(symbol->token.token_value)->is_func == 1) {
                node->son->son = copy_tree(symbol_finder_from_symbol_id(symbol->token.token_value)->type_tree->son->son);
            } else {
                node->son->son = copy_tree(symbol_finder_from_symbol_id(symbol->token.token_value)->type_tree);
            }            
            node->son->brother = symbol;
            node->son->token.token_number = SEM_TYPE;
            node->son->token.token_value = 0;
            
        } else if (node->son->token.token_number == STR_CHAR) {
            char str[12];
            snprintf(str, sizeof(str), "%d", (int)strlen(lexval_finder(node->son->token.token_value)) + 1);
            Node * type = node_maker(node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_CHAR, 0), KW_NOSIGN, 0), NULL, TYPE_ARRAY, lexval_manager(str)), node->son, SEM_TYPE, 0);
            node->son = type;
            
        } else if (node->son->token.token_number == OP_TILDE || node->son->token.token_number == OP_NEG) {
            if (!is_number(node->son->brother->son->son)) {
                printf("오류: 정수가 아닌 타입에 산술연산을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }

            node->son->brother = int_promotion(node->son->brother);

            Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
            type->brother = node->son;
            node->son = type;
            
        } else if (node->son->token.token_number == OP_LOGIC_NOT) {
            if (!is_scalar(node->son->brother->son->son)) {
                printf("오류: LOGIC NOT 연산의 피연산자로 scalar value를 사용하지 않고 있습니다. 종료합니다.\n");
                exit(1);
            }

            Node * type = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_SIGNED, 0), NULL, SEM_TYPE, 0);
            type->brother = node->son;
            node->son = type;
            
        } else if (node->son->token.token_number == OP_PRE_INCRE || node->son->token.token_number == OP_PRE_DECRE || node->son->token.token_number == OP_POST_INCRE || node->son->token.token_number == OP_POST_DECRE) {
            if (is_modifiable_lvalue(node->son->brother->son->brother)) {
                if (node->son->brother->son->son->token.token_number == KW_POINTER) {
                    printf("포인터에 증감연산을 수행합니다.\n");
                    if (type_tree_size(node->son->brother->son->son->son) == 0) {   // 포인터의 son 타입의 사이즈를 검사한다. 0일 경우, 사이즈를 알 수 없는 불완전 타입이라는 의미이므로 오류처리한다.
                        printf("오류: type size가 없는 void 타입을 가리키는 포인터에 증감 연산을 시도하고 있습니다. 종료합니다.\n");
                        exit(1);
                    }

                    Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                    type->brother = node->son;
                    node->son = type;
                } else {
                    printf("정수에 증감연산을 수행합니다.\n");
                    Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                    type->brother = node->son;
                    node->son = type;
                }
            } else {
                printf("오류: Modifiable lvalue가 아닌 곳에 증감연산을 시도하고 있습니다 종료합니다.\n");
                exit(1);
            }

            
            
        } else if (node->son->token.token_number == NT_CAST) {
            if (node->son->son->token.token_number != KW_VOID && ((!is_scalar(node->son->son) || !is_scalar(node->son->brother->son->son)))) {
                printf("오류: 비스칼라 타입이 관여된 캐스팅을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            if (node->son->son->token.token_number == TYPE_ARRAY) {
                printf("오류: 배열 타입으로 캐스팅을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            array_size_validate(node->son->son); 

        } else if (node->son->token.token_number == OP_ADD) {
            if ((is_number(node->son->brother->son->son)) && (is_number(node->son->brother->brother->son->son))) {
                printf("정수와 정수의 덧셈입니다.\n");
                node->son->brother = int_promotion(node->son->brother);   // 인자1 정수승격
                node->son->brother->brother = int_promotion(node->son->brother->brother);   // 인자2 정수승격

                type_checking_binop(node);
                Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else if ((node->son->brother->son->son->token.token_number == KW_POINTER) && (is_number(node->son->brother->brother->son->son))) {
                printf("포인터 + 정수 연산입니다.\n");
                if (type_tree_size(node->son->brother->son->son->son) == 0) {   // 포인터의 son 타입의 사이즈를 검사한다. 0일 경우, 사이즈를 알 수 없는 불완전 타입이라는 의미이므로 오류처리한다.
                    printf("오류: type size가 없는 void 타입을 가리키는 포인터에 덧셈을 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }

                node->son->brother->brother = int_promotion(node->son->brother->brother);   // 인자2 정수승격

                Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else if ((is_number(node->son->brother->son->son)) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER)) {
                printf("정수 + 포인터 연산입니다.\n");
                if (type_tree_size(node->son->brother->brother->son->son->son) == 0) {   // 포인터의 son 타입의 사이즈를 검사한다. 0일 경우, 사이즈를 알 수 없는 불완전 타입이라는 의미이므로 오류처리한다.
                    printf("오류: type size가 없는 void 타입을 가리키는 포인터에 덧셈을 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
                
                node->son->brother = int_promotion(node->son->brother);   // 인자1 정수승격

                Node * type = node_maker(copy_tree(node->son->brother->brother->son->son), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else if ((node->son->brother->son->son->token.token_number == KW_POINTER) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER)) {
                printf("오류: 포인터와 포인터의 산술연산을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            } else {
                printf("오류: 정수가 아닌 타입 사이의 산술연산을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            
            
            
        } else if (node->son->token.token_number == OP_SUB) {
            if ((is_number(node->son->brother->son->son)) && (is_number(node->son->brother->brother->son->son))) {
                printf("정수 - 정수 연산입니다.\n");
                node->son->brother = int_promotion(node->son->brother);   // 인자1 정수승격
                node->son->brother->brother = int_promotion(node->son->brother->brother);   // 인자2 정수승격

                type_checking_binop(node);
                Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else if ((node->son->brother->son->son->token.token_number == KW_POINTER) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER)) {
                printf("포인터 - 포인터 연산입니다.\n");
                if (compare_tree(node->son->brother->son->son, node->son->brother->brother->son->son) == 0) {
                    printf("서로 다른 타입의 포인터끼리 뺄셈을 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
                if (type_tree_size(node->son->brother->son->son->son) == 0) {   // 포인터의 son 타입의 사이즈를 검사한다. 0일 경우, 사이즈를 알 수 없는 불완전 타입이라는 의미이므로 오류처리한다.
                    printf("오류: type size가 없는 void 타입을 가리키는 포인터끼리 뺄셈을 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }

                Node * type = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_SIGNED, 0), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else if ((node->son->brother->son->son->token.token_number == KW_POINTER) && (is_number(node->son->brother->brother->son->son))) {
                printf("포인터 - 정수 연산입니다.\n");
                if (type_tree_size(node->son->brother->son->son->son) == 0) {   // 포인터의 son 타입의 사이즈를 검사한다. 0일 경우, 사이즈를 알 수 없는 불완전 타입이라는 의미이므로 오류처리한다.
                    printf("오류: type size가 없는 void 타입을 가리키는 포인터에 뺄셈을 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }

                node->son->brother->brother = int_promotion(node->son->brother->brother);   // 인자2 정수승격

                Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else if ((is_number(node->son->brother->son->son)) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER)) {
                printf("오류: 정수 - 포인터 연산을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            } else {
                printf("오류: 허용되지 않는 타입 사이의 산술연산을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            
            
            
        } else if (node->son->token.token_number == OP_MUL || node->son->token.token_number == OP_DIV || node->son->token.token_number == OP_MOD || node->son->token.token_number == OP_AND || node->son->token.token_number == OP_OR || node->son->token.token_number == OP_XOR) {
            if ((!is_number(node->son->brother->son->son)) || (!is_number(node->son->brother->brother->son->son))) {
                printf("오류: 정수가 아닌 타입 사이의 산술연산을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            node->son->brother = int_promotion(node->son->brother);   // 인자1 정수승격
            node->son->brother->brother = int_promotion(node->son->brother->brother);   // 인자2 정수승격

            type_checking_binop(node);
            
            Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
            type->brother = node->son;
            node->son = type;
            
        } else if (node->son->token.token_number == OP_SHL || node->son->token.token_number == OP_ASR) {
            if ((!is_number(node->son->brother->son->son)) || (!is_number(node->son->brother->brother->son->son))) {
                printf("오류: 정수가 아닌 타입 사이의 산술연산을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            node->son->brother = int_promotion(node->son->brother);   // 인자1 정수승격
            node->son->brother->brother = int_promotion(node->son->brother->brother);   // 인자2 정수승격

            Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
            type->brother = node->son;
            node->son = type;
            
        } else if (node->son->token.token_number == OP_EQ || node->son->token.token_number == OP_NE) {
            if ((node->son->brother->son->son->token.token_number == KW_POINTER) || (node->son->brother->brother->son->son->token.token_number == KW_POINTER)) {
                if ((node->son->brother->brother->son->brother->token.token_number == NUM_INT || node->son->brother->brother->son->brother->token.token_number == NUM_UINT || node->son->brother->brother->son->brother->token.token_number == NUM_LONG || node->son->brother->brother->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(node->son->brother->brother->son->brother->token.token_value)) == 0) {
                    // 인자 1이 포인터, 인자 2가 널 포인터 상수일 경우
                    Node * previous_exp = node->son->brother->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother->brother = exp;
                    
                } else if ((node->son->brother->son->brother->token.token_number == NUM_INT || node->son->brother->son->brother->token.token_number == NUM_UINT || node->son->brother->son->brother->token.token_number == NUM_LONG || node->son->brother->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(node->son->brother->son->brother->token.token_value)) == 0) {
                    // 인자 1이 널 포인터 상수, 인자 2가 포인터일 경우
                    Node * previous_exp = node->son->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother = exp;
                    
                } else if (compare_tree(node->son->brother->son->son, node->son->brother->brother->son->son)) {
                    // 인자 1과 인자 2의 타입이 같을 경우
                    // EQ/NE if문 끝에서 한번에 type노드를 채운다.
                } else if ((node->son->brother->son->son->token.token_number == KW_POINTER && node->son->brother->son->son->son->token.token_number == KW_VOID) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->son->son->son->token.token_number != KW_VOID)) {
                    // 인자 1이 널 포인터, 인자 2가 일반 포인터일 경우
                    Node * previous_exp = node->son->brother->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother->brother = exp;
                                    
                } else if ((node->son->brother->son->son->token.token_number == KW_POINTER && node->son->brother->son->son->son->token.token_number != KW_VOID) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->son->son->son->token.token_number == KW_VOID)) {
                    // 인자 1이 일반 포인터, 인자 2가 널 포인터일 경우
                    Node * previous_exp = node->son->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother = exp;
                                  
                } else {
                    printf("오류: 포인터에 다른 타입을 대입하려고 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
            } else if ((is_number(node->son->brother->son->son)) && (is_number(node->son->brother->brother->son->son))) {    // 두 피연산자가 모두 정수인 경우
                node->son->brother = int_promotion(node->son->brother);   // 인자1 정수승격
                node->son->brother->brother = int_promotion(node->son->brother->brother);   // 인자2 정수승격
                type_checking_binop(node);
            } else {
                printf("오류: 정수가 아닌 타입 사이의 비교 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }

            Node * type = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_SIGNED, 0), NULL, SEM_TYPE, 0);
            type->brother = node->son;
            node->son = type;
            
        } else if (node->son->token.token_number == OP_LT || node->son->token.token_number == OP_GT || node->son->token.token_number == OP_LE || node->son->token.token_number == OP_GE) {
            if ((node->son->brother->son->son->token.token_number == KW_POINTER) || (node->son->brother->brother->son->son->token.token_number == KW_POINTER)) {
                if ((node->son->brother->son->son->token.token_number == KW_POINTER) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER)) {
                    printf("포인터와 포인터의 대소비교 연산입니다.\n");
                    if (compare_tree(node->son->brother->son->son, node->son->brother->brother->son->son) == 0) {
                        printf("오류: 서로 다른 타입의 포인터끼리 비교를 시도하고 있습니다. 종료합니다.\n");
                        exit(1);
                    }
                    Node * type = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_SIGNED, 0), NULL, SEM_TYPE, 0);
                    type->brother = node->son;
                    node->son = type;
                }
                else {
                    printf("오류: 포인터와 정수의 대소비교를 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
            } else if ((is_number(node->son->brother->son->son)) && (is_number(node->son->brother->brother->son->son))) {    // 두 피연산자가 모두 정수인 경우
                node->son->brother = int_promotion(node->son->brother);   // 인자1 정수승격
                node->son->brother->brother = int_promotion(node->son->brother->brother);   // 인자2 정수승격
                type_checking_binop(node);

                Node * type = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_SIGNED, 0), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else {
                printf("오류: 정수가 아닌 타입 사이의 비교를 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            
        } else if (node->son->token.token_number == OP_LOGIC_AND || node->son->token.token_number == OP_LOGIC_OR) {
            if (!is_scalar(node->son->brother->son->son) || !is_scalar(node->son->brother->brother->son->son)) {
                printf("오류: LOGIC_AND/LOGIC_OR 연산의 피연산자로 scalar value를 사용하지 않고 있습니다. 종료합니다.\n");
                exit(1);
            }
            Node * type = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_SIGNED, 0), NULL, SEM_TYPE, 0);
            type->brother = node->son;
            node->son = type;
            
        } else if (node->son->token.token_number == OP_ASSIGN) {
            if ((node->son->brother->son->son->token.token_number == KW_POINTER) || (node->son->brother->brother->son->son->token.token_number == KW_POINTER)) {
                if ((node->son->brother->brother->son->brother->token.token_number == NUM_INT || node->son->brother->brother->son->brother->token.token_number == NUM_UINT || node->son->brother->brother->son->brother->token.token_number == NUM_LONG || node->son->brother->brother->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(node->son->brother->brother->son->brother->token.token_value)) == 0) {
                    Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                    Node * previous_exp = node->son->brother->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother->brother = exp;
                    
                    type->brother = node->son;
                    node->son = type;
                } else if (compare_tree(node->son->brother->son->son, node->son->brother->brother->son->son)) {
                    Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                    type->brother = node->son;
                    node->son = type;
                } else if (((node->son->brother->son->son->token.token_number == KW_POINTER && node->son->brother->son->son->son->token.token_number == KW_VOID) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->son->son->son->token.token_number != KW_VOID)) || ((node->son->brother->son->son->token.token_number == KW_POINTER && node->son->brother->son->son->son->token.token_number != KW_VOID) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->son->son->son->token.token_number == KW_VOID))) {
                    // 한 인자가 널 포인터, 다른 인자가 일반 포인터일 경우
                    Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                    Node * previous_exp = node->son->brother->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother->brother = exp;
                    
                    type->brother = node->son;
                    node->son = type;
                                    
                } else {
                    printf("오류: 포인터에 다른 타입을 대입하려고 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
            } else if ((is_number(node->son->brother->son->son)) && (is_number(node->son->brother->brother->son->son))) {    // 두 피연산자가 모두 정수인 경우
                Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                if ((type_rank_change(node->son->brother->son->son->brother->token.token_number, 0) != type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0)) || (node->son->brother->son->son->token.token_number != node->son->brother->brother->son->son->token.token_number)) {
                    Node * previous_exp = node->son->brother->brother;
                    Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->son->son->brother->token.token_number, 0), node->son->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother->brother = exp;
                }
                type->brother = node->son;
                node->son = type;
            } else if ((node->son->brother->son->son->token.token_number == KW_STRUCT) && (compare_tree(node->son->brother->son->son, node->son->brother->brother->son->son))) {    // 두 피연산자가 동일한 구조체인 경우
                Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else {
                printf("오류: 정수가 아닌 타입 사이의 대입을 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            
            
        } else if (node->son->token.token_number == OP_DECLR) {
            if (node->son->brother->brother->token.token_number == NT_INIT) {
                if (node->son->brother->son->son->token.token_number != TYPE_ARRAY && node->son->brother->son->son->token.token_number != KW_STRUCT) {
                    printf("오류: 배열이 아닌 변수의 초기화값으로 복합 초기화자가 왔습니다. 종료합니다.\n");
                    exit(1);
                }
                
                init_type_checker(node->son->brother->son->son, node->son->brother->brother);

                node->son = node_maker(copy_tree(node->son->brother->son->son), node->son, SEM_TYPE, 0);


            } else if (node->son->brother->brother->son->son->token.token_number == TYPE_ARRAY && node->son->brother->brother->son->son->son->brother != NULL && node->son->brother->brother->son->son->son->brother->token.token_number == KW_CHAR) {
                if (node->son->brother->son->son->token.token_number != TYPE_ARRAY || (node->son->brother->son->son->token.token_number == TYPE_ARRAY && (node->son->brother->son->son->son->brother == NULL || node->son->brother->son->son->son->brother->token.token_number != KW_CHAR))) {
                    printf("오류: char array가 아닌 곳에 문자열을 선언하고 있습니다. 종료합니다.\n");
                    exit(1);
                } else if (atoi(lexval_finder(node->son->brother->son->son->token.token_value)) < strlen(lexval_finder(node->son->brother->brother->son->brother->token.token_value))) {
                    printf("오류: char array 크기보다 큰 문자열을 선언하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
                
                Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;

            } else {
                if (node->son->brother->son->son->token.token_number == TYPE_ARRAY) {
                    printf("오류: 배열의 초기화값으로 단일 초기화자가 왔습니다. 종료합니다.\n");
                    exit(1);
                }
                if ((node->son->brother->son->son->token.token_number == KW_POINTER) || (node->son->brother->brother->son->son->token.token_number == KW_POINTER)) {
                    if ((node->son->brother->brother->son->brother->token.token_number == NUM_INT || node->son->brother->brother->son->brother->token.token_number == NUM_UINT || node->son->brother->brother->son->brother->token.token_number == NUM_LONG || node->son->brother->brother->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(node->son->brother->brother->son->brother->token.token_value)) == 0) {
                        Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                        Node * previous_exp = node->son->brother->brother;
                        Node * cast = node_maker(copy_tree(node->son->brother->son->son), previous_exp, NT_CAST, 0);
                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                        previous_exp->brother = NULL;
                        node->son->brother->brother = exp;
                        
                        type->brother = node->son;
                        node->son = type;
                    } else if (compare_tree(node->son->brother->son->son, node->son->brother->brother->son->son)) {
                        Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                        type->brother = node->son;
                        node->son = type;
                    } else if (((node->son->brother->son->son->token.token_number == KW_POINTER && node->son->brother->son->son->son->token.token_number == KW_VOID) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->son->son->son->token.token_number != KW_VOID)) || ((node->son->brother->son->son->token.token_number == KW_POINTER && node->son->brother->son->son->son->token.token_number != KW_VOID) && (node->son->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->son->son->son->token.token_number == KW_VOID))) {
                        // 한 인자가 널 포인터, 다른 인자가 일반 포인터일 경우
                        Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                        Node * previous_exp = node->son->brother->brother;
                        Node * cast = node_maker(copy_tree(node->son->brother->son->son), previous_exp, NT_CAST, 0);
                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                        previous_exp->brother = NULL;
                        node->son->brother->brother = exp;
                        
                        type->brother = node->son;
                        node->son = type;
                                        
                    } else {
                        printf("오류: 포인터에 다른 타입을 대입하려고 시도하고 있습니다. 종료합니다.\n");
                        exit(1);
                    }
                } else if ((is_number(node->son->brother->son->son)) && (is_number(node->son->brother->brother->son->son))) {    // 두 피연산자가 모두 정수인 경우
                    Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                    if ((type_rank_change(node->son->brother->son->son->brother->token.token_number, 0) != type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0)) || (node->son->brother->son->son->token.token_number != node->son->brother->brother->son->son->token.token_number)) {
                        Node * previous_exp = node->son->brother->brother;
                        Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->son->son->brother->token.token_number, 0), node->son->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                        previous_exp->brother = NULL;
                        node->son->brother->brother = exp;
                    }
                    type->brother = node->son;
                    node->son = type;
                } else if ((node->son->brother->son->son->token.token_number == KW_STRUCT) && (compare_tree(node->son->brother->son->son, node->son->brother->brother->son->son))) {    // 두 피연산자가 동일한 구조체인 경우
                        Node * type = node_maker(copy_tree(node->son->brother->son->son), NULL, SEM_TYPE, 0);
                        type->brother = node->son;
                        node->son = type;
                } else {
                    printf("오류: 정수가 아닌 타입 사이의 대입을 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
            }
            
        } else if (node->son->token.token_number == OP_QUESTION) {
            if (!is_scalar(node->son->brother->son->son)) {
                printf("오류: ? 연산의 condition으로 scalar value를 사용하지 않고 있습니다. 종료합니다.\n");
                exit(1);
            }
            if ((node->son->brother->brother->son->son->token.token_number == KW_POINTER) || (node->son->brother->brother->brother->son->son->token.token_number == KW_POINTER)) {
                if ((node->son->brother->brother->brother->son->brother->token.token_number == NUM_INT || node->son->brother->brother->brother->son->brother->token.token_number == NUM_UINT || node->son->brother->brother->brother->son->brother->token.token_number == NUM_LONG || node->son->brother->brother->brother->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(node->son->brother->brother->brother->son->brother->token.token_value)) == 0) {
                    Node * previous_exp = node->son->brother->brother->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother->brother->brother = exp;
                    
                } else if ((node->son->brother->brother->son->brother->token.token_number == NUM_INT || node->son->brother->brother->son->brother->token.token_number == NUM_UINT || node->son->brother->brother->son->brother->token.token_number == NUM_LONG || node->son->brother->brother->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(node->son->brother->brother->son->brother->token.token_value)) == 0) {
                    Node * previous_exp = node->son->brother->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->brother->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother->brother = exp;
                    
                } else if (compare_tree(node->son->brother->brother->son->son, node->son->brother->brother->brother->son->son)) {
                    // QUESTION if문 끝에서 한번에 type노드를 채운다.
                } else if ((node->son->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->son->son->son->token.token_number == KW_VOID) && (node->son->brother->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->brother->son->son->son->token.token_number != KW_VOID)) {
                    // 인자 1이 널 포인터, 인자 2가 일반 포인터일 경우
                    Node * previous_exp = node->son->brother->brother->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother->brother->brother = exp;
                                    
                } else if ((node->son->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->son->son->son->token.token_number != KW_VOID) && (node->son->brother->brother->brother->son->son->token.token_number == KW_POINTER && node->son->brother->brother->brother->son->son->son->token.token_number == KW_VOID)) {
                    // 인자 1이 일반 포인터, 인자 2가 널 포인터일 경우
                    Node * previous_exp = node->son->brother->brother;
                    Node * cast = node_maker(copy_tree(node->son->brother->brother->brother->son->son), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->son->brother->brother = exp;
                                  
                } else {
                    printf("오류: 포인터에 다른 타입을 대입하려고 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
            } else {    // 포인터가 아닌 경우들
                if (node->son->brother->brother->son->son->token.token_number == KW_VOID || node->son->brother->brother->brother->son->son->token.token_number == KW_VOID) {
                    // 분기의 타입이 void인 경우
                    if (node->son->brother->brother->son->son->token.token_number == KW_VOID && node->son->brother->brother->brother->son->son->token.token_number == KW_VOID) {

                    } else {
                        printf("? 연산의 두 분기에 void와 void가 아닌 타입이 섞여 있습니다. 종료합니다.\n");
                        exit(1);
                    }
                } else if ((node->son->brother->brother->son->son->token.token_number == KW_STRUCT) || (node->son->brother->brother->brother->son->son->token.token_number == KW_STRUCT)) {    
                    if (compare_tree(node->son->brother->brother->son->son, node->son->brother->brother->brother->son->son)) {
                        // 두 피연산자가 동일한 구조체인 경우.
                        // QUESTION if문 끝에서 한번에 type노드를 채운다.
                    } else {
                        printf("? 연산의 두 분기에 서로 다른 구조체가 섞여 있습니다. 종료합니다.\n");
                        exit(1);
                    }                    
                } else {
                    // 분기의 타입에 void가 없는 경우
                    node->son->brother->brother = int_promotion(node->son->brother->brother);   // 인자1 정수승격
                    node->son->brother->brother->brother = int_promotion(node->son->brother->brother->brother);   // 인자2 정수승격

                    if (compare_tree(node->son->brother->brother->son->son, node->son->brother->brother->brother->son->son) != 1) {   // 경우 1
                        if (node->son->brother->brother->son->son->token.token_number == node->son->brother->brother->brother->son->son->token.token_number) {    // 경우 2
                            if (type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0) > type_rank_change(node->son->brother->brother->brother->son->son->brother->token.token_number, 0)) {
                                Node * previous_exp = node->son->brother->brother->brother;
                                Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), node->son->brother->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                                Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother->brother->brother = exp;
                            } else if (type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0) < type_rank_change(node->son->brother->brother->brother->son->son->brother->token.token_number, 0)) {
                                Node * previous_exp = node->son->brother->brother;
                                Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->brother->son->son->brother->token.token_number, 0), node->son->brother->brother->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                                Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother->brother = exp;
                            } /*else if (type_rank_change(node->son->brother->son->son->token.token_number, 0) < type_rank_change(KW_INT, 0) && type_rank_change(node->son->brother->brother->son->son->token.token_number, 0) < type_rank_change(KW_INT, 0)) {
                                Node * previous_exp = node->son->brother;
                                Node * cast = node_maker(node_maker(NULL, NULL, KW_INT, 0), previous_exp, NT_CAST, 0);
                                Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother = exp;

                                previous_exp = node->son->brother->brother;
                                cast = node_maker(node_maker(NULL, NULL, KW_INT, 0), previous_exp, NT_CAST, 0);
                                exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother->brother = exp;
                            }*/
                        } else {  // 경우 3
                            if (node->son->brother->brother->son->son->token.token_number == KW_UNSIGNED && (type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0) >= type_rank_change(node->son->brother->brother->brother->son->son->brother->token.token_number, 0))) {
                                Node * previous_exp = node->son->brother->brother->brother;
                                Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), node->son->brother->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                                Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother->brother->brother = exp;
                            } else if (node->son->brother->brother->brother->son->son->token.token_number == KW_UNSIGNED && (type_rank_change(node->son->brother->brother->son->son->brother->token.token_number, 0) <= type_rank_change(node->son->brother->brother->brother->son->son->brother->token.token_number, 0))) {
                                Node * previous_exp = node->son->brother->brother;
                                Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->brother->son->son->brother->token.token_number, 0), node->son->brother->brother->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                                Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                previous_exp->brother = NULL;
                                node->son->brother->brother = exp;
                            } else {    // 경우 4
                                if (node->son->brother->brother->son->son->token.token_number == KW_SIGNED && (type_size_calc(node->son->brother->brother->son->son->brother) > type_size_calc(node->son->brother->brother->brother->son->son->brother))) {
                                    Node * previous_exp = node->son->brother->brother->brother;
                                    Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), node->son->brother->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                    previous_exp->brother = NULL;
                                    node->son->brother->brother->brother = exp;
                                } else if (node->son->brother->brother->brother->son->son->token.token_number == KW_SIGNED && (type_size_calc(node->son->brother->brother->son->son->brother) < type_size_calc(node->son->brother->brother->brother->son->son->brother))) {
                                    Node * previous_exp = node->son->brother->brother;
                                    Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->brother->son->son->brother->token.token_number, 0), node->son->brother->brother->brother->son->son->token.token_number, 0), previous_exp, NT_CAST, 0);
                                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                    previous_exp->brother = NULL;
                                    node->son->brother->brother = exp;
                                } else {    // 조건 5
                                    if (node->son->brother->brother->son->son->token.token_number == KW_SIGNED) {
                                        Node * previous_exp = node->son->brother->brother;
                                        Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), KW_UNSIGNED, 0), previous_exp, NT_CAST, 0);
                                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                        previous_exp->brother = NULL;
                                        node->son->brother->brother = exp;
                                        
                                        previous_exp = node->son->brother->brother->brother;
                                        cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->son->son->brother->token.token_number, 0), KW_UNSIGNED, 0), previous_exp, NT_CAST, 0);
                                        exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                        previous_exp->brother = NULL;
                                        node->son->brother->brother->brother = exp;
                                    } else if (node->son->brother->brother->brother->son->son->token.token_number == KW_SIGNED) {
                                        Node * previous_exp = node->son->brother->brother;
                                        Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->brother->son->son->brother->token.token_number, 0), KW_UNSIGNED, 0), previous_exp, NT_CAST, 0);
                                        Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                        previous_exp->brother = NULL;
                                        node->son->brother->brother = exp;
                                        
                                        previous_exp = node->son->brother->brother->brother;
                                        cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, node->son->brother->brother->brother->son->son->brother->token.token_number, 0), KW_UNSIGNED, 0), previous_exp, NT_CAST, 0);
                                        exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                                        previous_exp->brother = NULL;
                                        node->son->brother->brother->brother = exp;
                                    }
                                }
                            }
                        }
                    }
                }

            }
            Node * type = node_maker(copy_tree(node->son->brother->brother->son->son), NULL, SEM_TYPE, 0);
            type->brother = node->son;
            node->son = type;
                
            
        } else if (node->son->token.token_number == OP_DEREFER) {
            printf("DEREFER!!!!!!!!!!!!!!!!! :%d\n\n\n\n\n", node->son->brother->son->son->token.token_number);
            if (node->son->brother->son->son->token.token_number == KW_POINTER) {
                if (node->son->brother->son->son->son->token.token_number == KW_VOID) {
                    printf("VOID를 가리키는 포인터의 dereference를 사용 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
                /*Node * under_type = node->son->brother->son->son->son;
                free(node->son->brother->son->son);
                node->son->brother->son->son = under_type;*/
                
                Node * type = node_maker(copy_tree(node->son->brother->son->son->son), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else {
                printf("포인터가 아닌 곳에 dereference를 사용 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
        } else if (node->son->token.token_number == OP_ADDROF) {
            printf("ADDROF!!!!!!!!!!!!!!!!! :%d\n\n\n\n\n", node->son->brother->son->brother->token.token_number);
                /*Node * under_type = node->son->brother->son->son->son;
                free(node->son->brother->son->son);
                node->son->brother->son->son = under_type;*/
            if (is_lvalue(node->son->brother->son->brother)) {
                Node * type = node_maker(node_maker(copy_tree(node->son->brother->son->son), NULL, KW_POINTER, 0), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else {
                printf("lvalue가 아닌 곳에 addrof를 사용 시도하고 있습니다 종료합니다.\n");
                exit(1);
            }
            
        } else if (node->son->token.token_number == NT_EXP && node->son->brother->token.token_number == NT_ARRAY_EXP) { // 첨자 연산 타입검사.
            printf("subscript executing\n");
            Node * array_tree = node->son;
            
            if (node->son->son->son->token.token_number == KW_POINTER && is_number(node->son->brother->son->son->son)) {    // arr[5] 형식
                if (type_tree_size(node->son->son->son->son) == 0) {   // 포인터의 son 타입의 사이즈를 검사한다. 0일 경우, 사이즈를 알 수 없는 불완전 타입이라는 의미이므로 오류처리한다.
                    printf("오류: type size가 없는 void 타입을 가리키는 배열에 첨자 연산을 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }

                node->son = node_maker(copy_tree(node->son->son->son->son), NULL, SEM_TYPE, 0);
                node->son->brother = node_maker(NULL, NULL, NT_ARRAY_EXP, 0);
                node->son->brother->brother = node_maker(copy_tree(array_tree->son), NULL, NT_EXP, 0);
                node->son->brother->brother->brother = node_maker(copy_tree(array_tree->brother->son->son), NULL, NT_EXP, 0);
                node->son->brother->brother->brother = int_promotion(node->son->brother->brother->brother);   // 인자2 정수승격
            } else if (is_number(node->son->son->son) && node->son->brother->son->son->son->token.token_number == KW_POINTER) {   // 5[arr] 형식
                if (type_tree_size(node->son->brother->son->son->son->son) == 0) {   // 포인터의 son 타입의 사이즈를 검사한다. 0일 경우, 사이즈를 알 수 없는 불완전 타입이라는 의미이므로 오류처리한다.
                    printf("오류: type size가 없는 void 타입을 가리키는 배열에 첨자 연산을 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }

                node->son = node_maker(copy_tree(node->son->brother->son->son->son->son), NULL, SEM_TYPE, 0);
                node->son->brother = node_maker(NULL, NULL, NT_ARRAY_EXP, 0);
                node->son->brother->brother = node_maker(copy_tree(array_tree->brother->son->son), NULL, NT_EXP, 0);
                node->son->brother->brother->brother = node_maker(copy_tree(array_tree->son), NULL, NT_EXP, 0);
                node->son->brother->brother->brother = int_promotion(node->son->brother->brother->brother);   // 인자2 정수승격
            } 
            else {
                printf("오류: 잘못된 배열 배치입니다.\n");
                exit(1);
            }

            tree_malloc_cleaner(array_tree);

        } else if (node->son->token.token_number == KW_SIZEOF) {
            printf("sizeof operand\n");
            if (type_tree_size(node->son->brother->son->son) == 0) {   // 포인터의 son 타입의 사이즈를 검사한다. 0일 경우, 사이즈를 알 수 없는 불완전 타입이라는 의미이므로 오류처리한다.
                printf("오류: type size가 없는 void 타입의 사이즈를 찾으려 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }
            array_size_validate(node->son->brother->son->son); 

            Node * type = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_LONG, 0), KW_UNSIGNED, 0), NULL, SEM_TYPE, 0);
            type->brother = node->son;
            node->son = type;

        } else if (node->son->token.token_number == NT_EXP && node->son->brother != NULL && node->son->brother->token.token_number == NT_DOT) {
            printf("dot operand\n");
            if (node->son->son->son->token.token_number != KW_STRUCT || type_tree_size(node->son->son->son) == 0) {
                printf("오류: 구조체가 아니거나, 정상적으로 정의되지 않은 구조체에 dot 연산을 적용하려 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }

            Str_mem_info * member = member_finder_from_struct_using_member_name(struct_finder_from_struct_id(node->son->son->son->token.token_value), node->son->brother->son->token.token_value);

            Node * dot_tree = node->son;
            node->son = node_maker(copy_tree(member->type_tree), NULL, SEM_TYPE, 0);
            node->son->brother = node_maker(NULL, NULL, NT_DOT, 0);
            node->son->brother->brother = node_maker(copy_tree(dot_tree->son), NULL, NT_EXP, 0);
            node->son->brother->brother->brother = copy_tree(dot_tree->brother->son);

            tree_malloc_cleaner(dot_tree);
        } else if (node->son->token.token_number == NT_EXP && node->son->brother != NULL && node->son->brother->token.token_number == NT_ARROW) {
            printf("arrow operand\n");
            if (node->son->son->son->token.token_number != KW_POINTER || node->son->son->son->son->token.token_number != KW_STRUCT || type_tree_size(node->son->son->son->son) == 0) {
                printf("오류: 구조체가 아니거나, 정상적으로 정의되지 않은 구조체에 arrow 연산을 적용하려 시도하고 있습니다. 종료합니다.\n");
                exit(1);
            }

            Str_mem_info * member = member_finder_from_struct_using_member_name(struct_finder_from_struct_id(node->son->son->son->son->token.token_value), node->son->brother->son->token.token_value);

            Node * dot_tree = node->son;
            node->son = node_maker(copy_tree(member->type_tree), NULL, SEM_TYPE, 0);
            node->son->brother = node_maker(NULL, NULL, NT_ARROW, 0);
            node->son->brother->brother = node_maker(copy_tree(dot_tree->son), NULL, NT_EXP, 0);
            node->son->brother->brother->brother = copy_tree(dot_tree->brother->son);

            tree_malloc_cleaner(dot_tree);
        }


        if (node->son->brother->token.token_number == SEM_SYMBOL) {
            if (node->son->brother->brother != NULL && node->son->brother->brother->token.token_number == NT_ARG_LIST) {
                func_typetree_validate(node->son->brother);
            }
        }

        if (node->son->son->token.token_number == KW_STRUCT && type_tree_size(node->son->son) == 0 && node->token.token_value != 1) {
            printf("오류: 정의되지 않은 구조체를 가리키는 포인터의 dereference를 사용 시도하고 있습니다. 종료합니다.\n");
            exit(1);
        } else if (node->token.token_value != 1 && node->son->brother->token.token_number != OP_DECLR && node->son->son->token.token_number == TYPE_ARRAY) {  // 배열을 자동으로 포인터로 변환.
            printf("ARRAY to POINTER :%d\n\n\n\n\n", node->son->brother->token.token_number);
            
            Node * type = node_maker(node_maker(copy_tree(node->son->son->son), NULL, KW_POINTER, 0), NULL, SEM_TYPE, 0);
            type->brother = node_maker(NULL, node_maker(node->son, NULL, NT_EXP, 0), OP_ADDROF, 0);
            node->son = type;
            
        }
    } else if (node->token.token_number == KW_SWITCH) {
        if (!(node->son->son->son->brother != NULL && (node->son->son->son->brother->token.token_number == KW_INT || node->son->son->son->brother->token.token_number == KW_LONG || node->son->son->son->brother->token.token_number == KW_SHORT || node->son->son->son->brother->token.token_number == KW_CHAR))) {
            printf("오류: switch 문의 제어식으로 정수가 아닌 타입이 들어왔습니다: %d. 종료합니다.\n", node->son->son->son->token.token_number);
            exit(1);
        }
        if (type_rank_change(node->son->son->son->brother->token.token_number, 0) < type_rank_change(KW_INT, 0)) {
            Node * previous_exp = node->son;
            Node * cast = node_maker(node_maker(NULL, node_maker(NULL, NULL, KW_INT, 0), KW_SIGNED, 0), previous_exp, NT_CAST, 0);
            Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
            previous_exp->brother = NULL;
            node->son = exp;
        }
            
    } else if (node->token.token_number == NT_FUNC_DECLR) {    
        pop();
        func_depth--;
    }
    






    // *** CALL BROTHER ***
    if (node->brother != NULL) {
        ident_symbolizer(node->brother);
    }


    // *** AFTER PROCESSING ***
    if (node->token.token_number == KW_RETURN) {
        if (current_func_typetree->token.token_number == KW_VOID && node->brother != NULL) {
            printf("오류: void 타입의 함수가 리턴값을 가지고 있습니다. 종료합니다.\n");
            exit(1);
        } else if (current_func_typetree->token.token_number != KW_VOID) {
            if (node->brother == NULL) {
                printf("오류: void 타입이 아닌 함수가 리턴값을 가지고 있지 않습니다. 종료합니다.\n");
                exit(1);
            } else if (node->brother->son->son->token.token_number == KW_POINTER || current_func_typetree->token.token_number == KW_POINTER) {
                if ((node->brother->son->brother->token.token_number == NUM_INT || node->brother->son->brother->token.token_number == NUM_UINT || node->brother->son->brother->token.token_number == NUM_LONG || node->brother->son->brother->token.token_number == NUM_ULONG) && atoi(lexval_finder(node->brother->son->brother->token.token_value)) == 0) {
                    Node * type = node_maker(copy_tree(current_func_typetree), NULL, SEM_TYPE, 0);
                    Node * previous_exp = node->brother;
                    Node * cast = node_maker(copy_tree(current_func_typetree), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->brother = exp;
                        
                    type->brother = node->son;
                    node->son = type;
                } else if (compare_tree(node->brother->son->son, current_func_typetree)) {
                    Node * type = node_maker(copy_tree(node->brother->son->son), NULL, SEM_TYPE, 0);
                    type->brother = node->son;
                    node->son = type;
                } else if (((node->brother->son->son->token.token_number == KW_POINTER && node->brother->son->son->son->token.token_number == KW_VOID) && (current_func_typetree->token.token_number == KW_POINTER && current_func_typetree->son->token.token_number != KW_VOID)) || ((node->brother->son->son->token.token_number == KW_POINTER && node->brother->son->son->son->token.token_number != KW_VOID) && (current_func_typetree->token.token_number == KW_POINTER && current_func_typetree->son->token.token_number == KW_VOID))) {
                            // 한 인자가 널 포인터, 다른 인자가 일반 포인터일 경우
                            Node * type = node_maker(copy_tree(current_func_typetree), NULL, SEM_TYPE, 0);
                            Node * previous_exp = node->brother;
                            Node * cast = node_maker(copy_tree(current_func_typetree), previous_exp, NT_CAST, 0);
                            Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                            previous_exp->brother = NULL;
                            node->brother = exp;
                            
                            type->brother = node->son;
                            node->son = type;
                                            
                        } else {
                    printf("오류: 포인터에 다른 타입을 대입하려고 시도하고 있습니다. 종료합니다.\n");
                    exit(1);
                }
            } else if (is_number(node->brother->son->son) && is_number(current_func_typetree)) {
                if (compare_tree(node->brother->son->son, current_func_typetree) == 0) {
                    Node * previous_exp = node->brother;
                    Node * cast = node_maker(copy_tree(current_func_typetree), previous_exp, NT_CAST, 0);
                    Node * exp = node_maker(cast, previous_exp->brother, NT_EXP, 0);
                    previous_exp->brother = NULL;
                    node->brother = exp;
                }
            } else if ((node->brother->son->son->token.token_number == KW_STRUCT) && (compare_tree(node->brother->son->son, current_func_typetree))) {    // 두 피연산자가 동일한 구조체인 경우
                Node * type = node_maker(copy_tree(node->brother->son->son), NULL, SEM_TYPE, 0);
                type->brother = node->son;
                node->son = type;
            } else {
                printf("오류: 정수도 포인터도 아닌 잘못된 타입을 리턴하고 있습니다. 종료합니다.\n");
                exit(1);
            }
        }

        
    } else if (node->token.token_number == KW_IF) {
        if (!is_scalar(node->son->son->son)) {
            printf("오류: IF 문의 condition으로 scalar value를 사용하지 않고 있습니다. 종료합니다.\n");
            exit(1);
        }
        
    } else if (node->token.token_number == KW_WHILE) {
        if (!is_scalar(node->son->son->son)) {
            printf("오류: WHILE 문의 condition으로 scalar value를 사용하지 않고 있습니다. 종료합니다.\n");
            exit(1);
        }
        
    } else if (node->token.token_number == KW_DO) {
        if (!is_scalar(node->son->brother->son->son)) {
            printf("오류: WHILE 문의 condition으로 scalar value를 사용하지 않고 있습니다. 종료합니다.\n");
            exit(1);
        }
        
    } else if (node->token.token_number == KW_FOR) {
        if (node->son->son->brother->token.token_number == NT_EXP && !is_scalar(node->son->son->brother->son->son)) {
            printf("오류: FOR 문의 condition으로 scalar value를 사용하지 않고 있습니다. 종료합니다.\n");
            exit(1);
        }
        
    }




    printf("Ident_Symbolizer END: Node <%d, %d>\n", node->token.token_number, node->token.token_value);
}

// assign일 때 왼쪽이 Symbol인지 확인해야함. 틀리면 오류.
// DECLR INT ident ASSIGN 덩어리(107~33 라인)는 exp assign 형식(109->33)으로 바꿔줄 것.
// declr 노드들의 정보는 심볼테이블에 저장되었으니 필요없다.



// ********** END IDENT_SYMBOLIZER ***********











/* ********************************************
***********************************************
***********************************************
***********                         ***********
***********    LABEL TABLE QUEUE    ***********
***********                         ***********
***********************************************
***********************************************
******************************************** */

int label_id_count = 1;

int label_table_queue_limit;
int label_table_queue_top;
int label_table_queue_base;

Label_table ** label_table_queue;

void enqueue() {
    printf("Enqueuing Start. Current Table Queue Count: %d\n", label_table_queue_top);
    Label_table * label_table = malloc(sizeof(Label_table));
    label_table->limit = 8;
    label_table->count = 0;
    label_table->labels = malloc(sizeof(Label_info*) * 8);

    label_table_queue[label_table_queue_top++] = label_table;
    
    if (label_table_queue_top == label_table_queue_limit) {
        label_table_queue_limit *= 2;
        label_table_queue = realloc(label_table_queue, sizeof(Label_table*) * label_table_queue_limit);
    }

    printf("Enqueuing Finish. Current Table Queue Count: %d\n", label_table_queue_top);
}

void dequeue() {
    printf("Dequeuing\n");
    
    // 내부 전부 free 할것.
    for (int j = 0; j <= label_table_queue[label_table_queue_base]->count - 1; j++) {        // 테이블 내부 순회
        free(label_table_queue[label_table_queue_base]->labels[j]);
    }
    free(label_table_queue[label_table_queue_base]->labels);
    free(label_table_queue[label_table_queue_base]);
    

    label_table_queue_base++;
}


int label_name_saver(Node * label_node) {

    printf("Saving Label Name %d\n", label_node->token.token_value);
    
    Label_table * top_table = label_table_queue[label_table_queue_top - 1];

    //label_node->토큰밸류 와 같은 라벨네임이 있는지 현재 테이블 순회해 검토. 있다면 오류 발생.
    for (int j = 0; j <= top_table->count - 1; j++) {        // 테이블 내부 순회
        // printf("DEBUG. j: %d\n", j);
        if (top_table->labels[j] == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
            //printf("DEBUG. Table[%d] is NULL. Break.\n", j);
            break;
        } else if (label_node->token.token_value == top_table->labels[j]->name) {
            printf("오류: 이미 선언된 Label Name <%d, %d>입니다. 종료합니다.\n", label_node->token.token_number, label_node->token.token_value);
            exit(1);
        }
    }

    printf("정상: 이전에 선언되지 않은 Label Name <%d, %d>입니다. 계속 진행합니다.\n", label_node->token.token_number, label_node->token.token_value);

    Label_info * label = malloc(sizeof(Label_info));
    label->name = label_node->token.token_value;
    label->id = label_id_count++;

    top_table->labels[top_table->count++] = label;

    if (top_table->count == top_table->limit) {
        top_table->limit *= 2;
        top_table->labels = realloc(top_table->labels, sizeof(Label_info*) * top_table->limit);
    }

    printf("\n***** Label Making End. Made Label's info: *****\n");
    printf("\tName: %d\n", top_table->labels[top_table->count - 1]->name);
    printf("\tID: %d\n", top_table->labels[top_table->count - 1]->id);
    
    return top_table->labels[top_table->count - 1]->id;
}

int label_name_finder(int label_token_value) {
    Label_table * base_table = label_table_queue[label_table_queue_base];
    
    for (int j = 0; j <= base_table->count - 1; j++) {        // 테이블 내부 순회
        if (base_table->labels[j] == NULL) {     // 테이블 및 info들 초기화 하도록 수정해야 함.
            printf("DEBUG: label_table_queue[%d][%d] is NULL\n", label_table_queue_base, j);
            break;
        } else if (label_token_value == base_table->labels[j]->name) {
            printf("DEBUG: %d는 label_table_queue[%d][%d]에 정상적으로 선언된 심볼입니다.\n", label_token_value, label_table_queue_base, j);
            return base_table->labels[j]->id;
        }

        printf("DEBUG: label_table_queue[%d][%d]'s name is %d\n", label_table_queue_base, j, base_table->labels[j]->name);
    }
    

    printf("오류: 선언되지 않은 Symbol Name %d을 사용하려 합니다. 종료합니다.\n", label_token_value);
    exit(1);    // 미선언 라벨 사용 시도한 경우.
}











/* *******************************************
**********************************************
**********************************************
***********                        ***********
***********    CASE TABLE STACK    ***********
***********                        ***********
**********************************************
**********************************************
******************************************* */

int case_table_list_limit;
int case_table_list_count;

int case_table_stack_limit;
int case_table_stack_count;

Switch_table ** case_table_list;
Switch_table ** case_table_stack;

void push_switch() {
    printf("Pushing Start. Current Case Table stack count: %d\n", case_table_stack_count);
    Switch_table * case_table = malloc(sizeof(Switch_table));
    case_table->limit = 8;
    case_table->count = 0;
    case_table->cases = malloc(sizeof(Switch_info*) * 8);
    case_table_stack[case_table_stack_count++] = case_table;
    
    if (case_table_stack_count == case_table_stack_limit) {
        case_table_stack_limit *= 2;
        case_table_stack = realloc(case_table_stack, sizeof(Switch_table*) * case_table_stack_limit);
    }

    printf("Pushing Finish. Current Table stack count: %d.\n", case_table_stack_count);
}

int pop_switch() {
    printf("Popping\n");
    case_table_list[case_table_list_count++] = case_table_stack[--case_table_stack_count];
    case_table_stack[case_table_stack_count] = NULL;
    
    if (case_table_list_count == case_table_list_limit) {
        case_table_list_limit *= 2;
        case_table_list = realloc(case_table_list, sizeof(Switch_table*) * case_table_list_limit);
    }

    if ((case_table_stack_count <= case_table_stack_limit / 4) && (case_table_stack_count > 0)) {
        case_table_stack_limit /= 2;
        case_table_stack = realloc(case_table_stack, sizeof(Switch_table*) * case_table_stack_limit);
    }

    return case_table_list_count - 1;
}


int case_saver(int case_val) {
    int case_val_int = atoi(lexval_finder(case_val));
    Switch_table * top_table = case_table_stack[case_table_stack_count - 1];

    printf("Saving Case Value %d\n", case_val_int);

    //case_val와 같은 값이 있는지 현재 테이블 순회해 검토. 있다면 오류 발생.
    for (int j = 0; j <= top_table->count - 1; j++) {        // 테이블 내부 순회
        printf("DEBUG. j: %d\n", j);
        if ((case_val_int == atoi(lexval_finder(top_table->cases[j]->name))) && (top_table->cases[j]->is_default == 0)) {
            printf("오류: 이미 선언된 Case Value %d입니다. 종료합니다.\n", case_val_int);
            exit(1);
        }
    }

    printf("정상: 이전에 선언되지 않은 Case Value %d입니다. 계속 진행합니다.\n", case_val_int);

    Switch_info * case_label = malloc(sizeof(Switch_info));
    case_label->is_default = 0;
    case_label->name = case_val;
    case_label->id = label_id_count++;
    
    top_table->cases[top_table->count++] = case_label;

    if (top_table->count == top_table->limit) {
        top_table->limit *= 2;
        top_table->cases = realloc(top_table->cases, sizeof(Switch_info*) * top_table->limit);
    }

    printf("Case Value %d를 ID %d로 Table %d에 저장했습니다.\n", case_val_int, top_table->cases[top_table->count - 1]->id, case_table_stack_count - 1);

    return top_table->cases[top_table->count - 1]->id;
}


int default_saver() {
    Switch_table * top_table = case_table_stack[case_table_stack_count - 1];

    printf("Saving Default\n");

    //default가 이미 있는지 현재 테이블 순회해 검토. 있다면 오류 발생.
    for (int j = 0; j <= top_table->count - 1; j++) {        // 테이블 내부 순회
        printf("DEBUG. j: %d\n", j);
        if (top_table->cases[j]->is_default == 1) {
            printf("오류: 한 개의 Switch 문 안에 두개 이상의 default가 사용되었습니다. 종료합니다.\n");
            exit(1);
        }
    }


    printf("정상: default가 사용된 적 없는 Switch 문입니다. 계속 진행합니다.\n");

    Switch_info * case_label = malloc(sizeof(Switch_info));
    case_label->is_default = 1;
    case_label->name = 0;
    case_label->id = label_id_count++;
    
    top_table->cases[top_table->count++] = case_label;

    if (top_table->count == top_table->limit) {
        top_table->limit *= 2;
        top_table->cases = realloc(top_table->cases, sizeof(Switch_info*) * top_table->limit);
    }

    printf("Default를 ID %d로 Table %d에 저장했습니다.\n", top_table->cases[top_table->count - 1]->id, case_table_stack_count - 1);

    return top_table->cases[top_table->count - 1]->id;
}











/* ******************************************
*********************************************
*********************************************
***********                       ***********
***********    LABEL CONNECTOR    ***********
***********                       ***********
*********************************************
*********************************************
****************************************** */




int inside_func;

int can_break = 0;
int can_continue = 0;



void label_name_checker (Node * node) {
    printf("label_name_checker Start: Node <%d, %d>\n", node->token.token_number, node->token.token_value);


    // *** IN ***
    if (node->token.token_number == NT_FUNC_DECLR && node->son->brother->brother->brother != NULL) {
        inside_func++;
        enqueue();

    } else if (node->token.token_number == KW_WHILE || node->token.token_number == KW_DO || node->token.token_number == KW_FOR || node->token.token_number == KW_SWITCH) {
        if (node->token.token_number != KW_SWITCH) {
            can_continue++;
        }

        can_break++;
        
    } else if (node->token.token_number == NT_LABEL) {
        if (inside_func == 1) {
            int label_id = label_name_saver(node);
            node->token.token_value = label_id;
        } else {
            printf("오류! 함수 바깥에서 라벨이 발견되었습니다. 종료합니다: <%d, %d>\n", node->token.token_number, node->token.token_value);
            exit(1);
        }
    } else if (node->token.token_number == KW_BREAK) {
        if (can_break < 1) {
            printf("오류! 사용할 수 없는 위치에서 BREAK가 발견되었습니다. 종료합니다.\n");
            exit(1);
        }
    } else if (node->token.token_number == KW_CONTINUE) {
        if (can_continue < 1) {
            printf("오류! 사용할 수 없는 위치에서 CONTINUE가 발견되었습니다. 종료합니다.\n");
            exit(1);
        }
    }


    // *** CALL SON ***
    if (node->son != NULL) {
        label_name_checker(node->son);
    }


    // *** OUT ***
    if (node->token.token_number == NT_FUNC_DECLR && node->son->brother->brother->brother != NULL) {
        inside_func--;

    } else if (node->token.token_number == KW_WHILE || node->token.token_number == KW_DO || node->token.token_number == KW_FOR || node->token.token_number == KW_SWITCH) {
        if (node->token.token_number != KW_SWITCH) {
            can_continue--;
        }

        can_break--;
        
    }


    // *** CALL BROTHER ***
    if (node->brother != NULL) {
        label_name_checker(node->brother);
    }
}



void goto_name_checker (Node * node) {
    printf("goto_name_checker Start: Node <%d, %d>\n", node->token.token_number, node->token.token_value);


    // *** IN ***
    if (node->token.token_number == NT_FUNC_DECLR && node->son->brother->brother->brother != NULL) {
        inside_func++;

    } else if (node->token.token_number == KW_GOTO) {
        if (inside_func == 1) {
            int label_id = label_name_finder(node->token.token_value);
            node->token.token_value = label_id;
        } else {
            printf("오류! 함수 바깥에서 라벨이 발견되었습니다. 종료합니다: <%d, %d>\n", node->token.token_number, node->token.token_value);
            exit(1);
        }
    }


    // *** CALL SON ***
    if (node->son != NULL) {
        goto_name_checker(node->son);
    }


    // *** OUT ***
    if (node->token.token_number == NT_FUNC_DECLR && node->son->brother->brother->brother != NULL) {
        dequeue();
        inside_func--;
    }


    // *** CALL BROTHER ***
    if (node->brother != NULL) {
        goto_name_checker(node->brother);
    }
}




/**/

// int값을 받아 저장해두는 테이블의 스택이면 충분할듯. ID는 안됨->value를 보고 결정해야 하기에. 네임만 받아서 현재 테이블 상의 중복만 체크.
// int malloc의 malloc






///


int switch_depth = 0;

void switch_checker (Node * node) {
    printf("switch_checker Start: Node <%d, %d>\n", node->token.token_number, node->token.token_value);


    // *** IN ***
    if (node->token.token_number == KW_SWITCH) {
        switch_depth++;
        push_switch();

    } else if (node->token.token_number == KW_CASE) {
        if (switch_depth >= 1) {
            int case_val = case_calculator(node->son->son->brother);
            int case_id = case_saver(case_val);
            node->token.token_value = case_id;

            tree_malloc_cleaner(node->son);
            node->son = NULL;

        } else {
            printf("오류! SWITCH 바깥에서 CASE가 발견되었습니다. 종료합니다: <%d, %d>\n", node->token.token_number, node->token.token_value);
            exit(1);
        }
    } else if (node->token.token_number == KW_DEFAULT) {
        if (switch_depth >= 1) {
            int default_id = default_saver();
            node->token.token_value = default_id;
        } else {
            printf("오류! SWITCH 바깥에서 DEFAULT가 발견되었습니다. 종료합니다: <%d, %d>\n", node->token.token_number, node->token.token_value);
            exit(1);
        }
    }


    // *** CALL SON ***
    if (node->son != NULL) {
        switch_checker(node->son);
    }


    // *** OUT ***
    if (node->token.token_number == KW_SWITCH) {
        switch_depth--;
        int case_table_num = pop_switch();
        node->token.token_value = case_table_num;
    }


    // *** CALL BROTHER ***
    if (node->brother != NULL) {
        switch_checker(node->brother);
    }
}




int case_calculator (Node * node) {
    if (node->token.token_number == NUM_INT || node->token.token_number == NUM_LONG || node->token.token_number == NUM_UINT || node->token.token_number == NUM_ULONG) {
        return node->token.token_value;
    } else {
        printf("오류: case의 값으로 동적 exp가 들어왔습니다: <%d, %d>\n", node->token.token_number, node->token.token_value);
        exit(1);
    }
}



void label_connector (Node * node) {
    printf("라벨 네임 체킹을 시작합니다.\n");
    inside_func = 0;
    label_name_checker(node);
    printf("라벨 네임 체킹을 완료했습니다.\n고투 네임 체킹을 시작합니다.\n");
    inside_func = 0;
    goto_name_checker(node);
    printf("고투 네임 체킹을 완료했습니다.\n스위치 체킹을 시작합니다.\n");
    switch_checker(node);

}







/* *********************************************
************************************************
************************************************
***********                          ***********
***********    SYMBOL TABLE STACK    ***********
***********                          ***********
************************************************
************************************************
********************************************* */

int reverting_compound_assign_amount = OP_ADDEQ - OP_ADD;

void reverting_compound_assign(Node * node) {
    // *** IN ***
    if (node->token.token_number >= OP_ADDEQ && node->token.token_number <= OP_ASREQ) {
        if (node->brother->son == NULL) {
            printf("ERROR: Symbol이 아닌 토큰 <%d, %d>에 값 대입중. 종료합니다.\n", node->brother->token.token_number, node->brother->token.token_value);
            exit(1);
        }
        Node * cal = node_maker(NULL, NULL, NT_EXP, 0);
        Node * op = node_maker(NULL, NULL, node->token.token_number - reverting_compound_assign_amount, 0);
        Node * val = node_maker(copy_tree(node->brother->son), node->brother->brother, NT_EXP, 0);

        cal->son = op;
        op->brother = val;

        node->token.token_number = OP_ASSIGN;
        node->brother->brother = cal;
    }
    


    // *** CALL SON ***
    if (node->son != NULL) {
        reverting_compound_assign(node->son);
    }


    // *** OUT ***
    


    // *** CALL BROTHER ***
    if (node->brother != NULL) {
        reverting_compound_assign(node->brother);
    }
}















/* *******************************
**********************************
**********************************
***********            ***********
***********    MAIN    ***********
***********            ***********
**********************************
**********************************
******************************* */




Node * semantic_analyzer(Node * parse_input, char * symbast_name)
{
    symbol_table_list_limit = 8;
    symbol_table_list_count = 0;
    symbol_table_stack_limit = 4;
    symbol_table_stack_count = 0;
    symbol_table_list = calloc(symbol_table_list_limit, sizeof(Symbol_table*));
    symbol_table_stack = calloc(symbol_table_stack_limit, sizeof(Symbol_table*));

    func_table = malloc(sizeof(Symbol_table));
    func_table->limit = 4;
    func_table->count = 0;
    func_table->symbols = malloc(sizeof(Symbol_info*) * func_table->limit);

    label_table_queue_limit = 4;
    label_table_queue_top = 0;
    label_table_queue_base = 0;
    label_table_queue = calloc(label_table_queue_limit, sizeof(Label_table*));
    
    case_table_list_limit = 8;
    case_table_list_count = 0;
    case_table_stack_limit = 4;
    case_table_stack_count = 0;
    case_table_list = calloc(case_table_list_limit, sizeof(Switch_table*));
    case_table_stack = calloc(case_table_stack_limit, sizeof(Switch_table*));
    
    struct_table_list_limit = 8;
    struct_table_list_count = 0;
    struct_table_stack_limit = 4;
    struct_table_stack_count = 0;
    struct_table_list = calloc(struct_table_list_limit, sizeof(Struct_table*));
    struct_table_stack = calloc(struct_table_stack_limit, sizeof(Struct_table*));

    
    Node * symbolized_ast;


    FILE *symbastfp = fopen(symbast_name, "w");         // 처리 결과 ast를 저장할 파일 오픈

    if (symbastfp == NULL) {           // 두 파일 중 하나라도 열지 못할 시 비정상 종료
        printf("Semantic analyze 결과를 저장할 파일 읽기 실패. 시도한 파일명: %s\n", symbast_name);
        exit(1);
    }


    reverting_compound_assign(parse_input);
    symbolized_ast = parse_input;

    push_struct();
    struct_checker(symbolized_ast);
    pop_struct();

    push();
    ident_symbolizer(symbolized_ast);
    pop();
    printf("Ident Symbolizer가 정상적으로 완료되었습니다.\n");

    label_connector(symbolized_ast);
    printf("Label Connector가 정상적으로 완료되었습니다.\n");

    bin_tree_printer(symbolized_ast);
    bin_tree_file_printer(symbolized_ast, symbastfp);

    printf("Semantic analyzing Finished.\n");
    fclose(symbastfp);
    return symbolized_ast;
}