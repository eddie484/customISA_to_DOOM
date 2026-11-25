#include "gisa_compiler.h"


void lexer_result_printer(Lexer_result lexer_result){

    printf("\n\n\n*** Lexing result test start ***\n");

    printf("lexeme count = %d\n", lexer_result.lexeme_count);
    for (int i = 0; i < lexer_result.lexeme_count; i++) {
        printf("lexeme number %d: <%d, %d>\n", i, lexer_result.lexeme_list[i].token_number, lexer_result.lexeme_list[i].token_value);
    }

    printf("\nvalue table count = %d\n", lexer_result.value_count);
    for (int i = 0; i < lexer_result.value_count; i++) {
        printf("value table number %d: <%s, %d>\n", i, lexer_result.value_table[i].lexeme_name, lexer_result.value_table[i].name_number);
    }

    printf("*** Lexing result test finish ***\n\n\n");
}


void node_printer(Node * node, int depth){
    for (int i = 0; i < depth; i++){
        printf("\t");
    }
    printf("<%d, %d>\n", node->token.token_number, node->token.token_value);
    
    if (node->son != NULL) {
        int new_depth = depth + 1;
        node_printer(node->son, new_depth);
    }
    
    if (node->brother != NULL) {
        node_printer(node->brother, depth);
    }
}


void bin_tree_printer(Node * tree_top){

    printf("\n\n\n*** Binary tree print start ***\n");

    int depth = 0;
    node_printer(tree_top, depth);

}


void node_file_printer(Node * node, int depth, FILE *parsefp){
    for (int i = 0; i < depth; i++){
        fprintf(parsefp, "\t");
    }
    fprintf(parsefp, "<%d, %d>\n", node->token.token_number, node->token.token_value);
    
    if (node->son != NULL) {
        int new_depth = depth + 1;
        node_file_printer(node->son, new_depth, parsefp);
    }
    
    if (node->brother != NULL) {
        node_file_printer(node->brother, depth, parsefp);
    }
}


void bin_tree_file_printer(Node * tree_top, FILE *parsefp){

    int depth = 0;
    node_file_printer(tree_top, depth, parsefp);

}


void tree_malloc_cleaner(Node * node) {
    if (node->son != NULL) {
        tree_malloc_cleaner(node->son);
    }
    
    if (node->brother != NULL) {
        tree_malloc_cleaner(node->brother);
    }

    free(node);
}


Node * node_maker(Node * n_son, Node * n_brother, int n_num, int n_val) {
    Node * n = malloc(sizeof(Node));
    
    n->son = n_son;        
    n->brother = n_brother;
    n->token.token_number = n_num;
    n->token.token_value = n_val;

    return n;
}


Node * line_maker(int line_type, int p1_num, int p1_val, int p2_num, int p2_val, int p3_num, int p3_val) {
    Node * n = malloc(sizeof(Node));

    Node * x1 = malloc(sizeof(Node));
    Node * x2 = malloc(sizeof(Node));
    Node * x3 = malloc(sizeof(Node));
    Node * x4 = malloc(sizeof(Node));

    x1->son = NULL;     
    x1->brother = x2;
    x1->token.token_number = line_type;
    x1->token.token_value = 0;

    x2->son = NULL;     
    x2->brother = x3;
    x2->token.token_number = p1_num;
    x2->token.token_value = p1_val;

    x3->son = NULL;     
    x3->brother = x4;
    x3->token.token_number = p2_num;
    x3->token.token_value = p2_val;

    x4->son = NULL;     
    x4->brother = NULL;
    x4->token.token_number = p3_num;
    x4->token.token_value = p3_val;
        

    n->son = x1;        
    n->brother = NULL;
    n->token.token_value = 0;

    if ((line_type >= 200 && line_type < 300) || (line_type >= 400 && line_type < 500)) {
        n->token.token_number = ASM_LINE;
    } else {
        n->token.token_number = TAG_LINE;
    }

    return n;
}


Node * get_son(Node * node) {
    return node->son;
}

Node * get_brother(Node * node) {
    return node->brother;
}


Node * copy_tree(Node * node) {
    if (node == NULL) {
        return NULL;
    }

    Node * n = node_maker(NULL, NULL, node->token.token_number, node->token.token_value);

    if (node->son != NULL) {
        n->son = copy_tree(node->son);
    }

    if (node->brother != NULL) {
        n->brother = copy_tree(node->brother);
    }

    return n;
}

int compare_tree(Node * node_A, Node * node_B) {    // 같은 경우 return 1, 다른 경우 return 0.
    if (node_A == NULL && node_B == NULL) {
        return 1;
    } else if ((node_A != NULL && node_B == NULL) || (node_A == NULL && node_B != NULL)) {
        return 0;
    }

    int result;
    int result_son;
    int result_brother;
    if (node_A->token.token_number == node_B->token.token_number && node_A->token.token_value == node_B->token.token_value) {
        result = 1;
    } else {
        result = 0;
    }

    if ((node_A->son != NULL && node_B->son == NULL) || (node_A->son == NULL && node_B->son != NULL) || (node_A->brother != NULL && node_B->brother == NULL) || (node_A->brother == NULL && node_B->brother != NULL)) {
        return 0;
    }

    if (node_A->son != NULL && node_B->son != NULL) {
        result_son = compare_tree(node_A->son, node_B->son);
    } else {
        result_son = 1;
    }

    if (node_A->brother != NULL && node_B->brother != NULL) {
        result_brother = compare_tree(node_A->brother, node_B->brother);
    } else {
        result_brother = 1;
    }

    return (result && result_son && result_brother);
}

int is_tree_having_token_number(Node * node, int number) {
    int result = 0;
    if (node->token.token_number == number) result = 1;
    if(node->son != NULL) if (is_tree_having_token_number(node->son, number)) result = 1;
    if(node->brother != NULL) if (is_tree_having_token_number(node->brother, number)) result = 1;
    
    return result;
}

int char_to_ascii (char * val) {
    int ascii_val;
    if (val[0] == '\\') {
        switch (val[1]) {
            case '\'': {
                ascii_val = 39;
                break;
            }                
            case '\"': {
                ascii_val = 34;
                break;
            }                
            case '\?': {
                ascii_val = 63;
                break;
            }                
            case '\\': {
                ascii_val = 92;
                break;
            }                
            case 'a': {
                ascii_val = 7;
                break;
            }                
            case 'b': {
                ascii_val = 8;
                break;
            }                
            case 'f': {
                ascii_val = 12;
                break;
            }                
            case 'n': {
                ascii_val = 10;
                break;
            }                
            case 'r': {
                ascii_val = 13;
                break;
            }                
            case 't': {
                ascii_val = 9;
                break;
            }                
            case 'v': {
                ascii_val = 11;
                break;
            }                
        }
    } else ascii_val = val[0];
    return ascii_val;
}


void node_token_changer(Node * node_A, Node * node_B) {
    Lexeme a_token = node_A->token;

    node_A->token = node_B->token;
    node_B->token = a_token;

    return;
}

void node_son_changer(Node * node_A, Node * node_B) {
    Node * a_son = node_A->son;

    node_A->son = node_B->son;
    node_B->son = a_son;

    return;
}

void node_brother_changer(Node * node_A, Node * node_B) {
    Node * a_brother = node_A->brother;

    node_A->brother = node_B->brother;
    node_B->brother = a_brother;
    
    return;
}

Node * calc_eq_destination_finder(Node * node) {
    if (node->token.token_number == TAG_NOP) return node;
    else if (node->son->brother->son->token.token_number == TAG_LOAD) return node->son;
    else return calc_eq_destination_finder(node->son);
}