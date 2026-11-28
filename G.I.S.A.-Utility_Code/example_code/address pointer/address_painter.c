int scan_uart(void) {
    return 0;
}

int print_uart(void) {
    return 0;
}

int string_printer(char * input) {
    return 0;
}

int string_scanner(char * data_place) {
    int i = 0;
    while(1) {
        char input = scan_uart();
        if (input == 13) {
            data_place[i] = 0;
            return 0;
        } else if (input == 8 || input == 127) {
            if (i != 0) {
                i -= 1;
                data_place[i] = 0;
            }
        } else {
            data_place[i] = input;
            i += 1;
        }
    }
    
    return 1;
}

void print_hdmi(int x, int y, int color) {
}

unsigned int atoui(char ascii[5]) {
    int val = 0;
    for (int i = 0; i < 5; i++) {
        if (ascii[i] >= 48 && ascii[i] <= 57) {
            val = val * 10 + (ascii[i] - 48);
        } else break;
    }
    return val;
}

int address_painter(void) {
    char x[5];
    char y[5];
    char color[5];
    int x_num;
    int y_num;
    int color_num;
    while(1) {
        string_printer("Please set x address: ");
        string_scanner(x);
        x_num = atoui(x);
        string_printer(x);
        string_printer("\n");

        string_printer("Please set y address: ");
        string_scanner(y);
        y_num = atoui(y);
        string_printer(y);
        string_printer("\n");

        string_printer("Please set the color: ");
        string_scanner(color);
        color_num = atoui(color);
        string_printer(color);
        string_printer("\n");

        print_hdmi(x_num, y_num, color_num);
        
        string_printer("Position (");
        string_printer(x);
        string_printer(", ");
        string_printer(y);
        string_printer(") is painted to ");
        string_printer(color);
        string_printer("!\n\n");
    }
}