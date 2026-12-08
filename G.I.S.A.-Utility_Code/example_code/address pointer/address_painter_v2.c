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
void palette_changer(int index, int color) {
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

void draw_vline(int x, int y_top, int y_bottom, int color) {
    for (int y = y_top; y < y_bottom; y++) {
        print_hdmi(x, y, color);
    }
}

void draw_hline(int y, int x_left, int x_right, int color) {
    for (int x = x_left; x < x_right; x++) {
        print_hdmi(x, y, color);
    }
}

void draw_rect(int x_left, int y_top, int width, int height, int color) {
    int x_right = x_left + width;
    int y_bottom = y_top + height;
    
    for (int i = 0; i < height; i++) {
        print_hdmi(x_left, i + y_top, color);
    }
    for (int i = 0; i < height; i++) {
        print_hdmi(x_right, i + y_top, color);
    }
    
    for (int i = 0; i < width; i++) {
        print_hdmi(i + x_left, y_top, color);
    }
    for (int i = 0; i < width; i++) {
        print_hdmi(i + x_left, y_bottom, color);
    }
}

void fill_rect(int x_left, int y_top, int width, int height, int color) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            print_hdmi(x_left + i, y_top + j, color);
        }
    }
}

int main(void) {
    char mode[5];
    int mode_num;

    while(1) {
        string_printer("1: Paint Dot\n");
        string_printer("2: Palette Change\n");
        string_printer("3: Draw Vertical Line\n");
        string_printer("4: Draw Horizontal Line\n");
        string_printer("5: Draw Rectangle\n");
        string_printer("6: Fill Rectangle\n");
        string_scanner(mode);
        mode_num = atoui(mode);
        switch (mode_num) {
            case (1): {
                char x[5];
                char y[5];
                char color[5];
                int x_num;
                int y_num;
                int color_num;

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
                break;
            }

            case (2): {
                char index[5];
                char color[5];
                int index_num;
                int color_num;

                string_printer("Please set index address: ");
                string_scanner(index);
                index_num = atoui(index);
                string_printer(index);
                string_printer("\n");

                string_printer("Please set the color: ");
                string_scanner(color);
                color_num = atoui(color);
                string_printer(color);
                string_printer("\n");

                palette_changer(index_num, color_num);
                
                string_printer("Index address ");
                string_printer(index);
                string_printer(" is changed to ");
                string_printer(color);
                string_printer("!\n\n");
                break;
            }
                
            case (3): {
                char x[5];
                char y_top[5];
                char y_bottom[5];
                char color[5];
                int x_num;
                int y_top_num;
                int y_bottom_num;
                int color_num;

                string_printer("Please set x address: ");
                string_scanner(x);
                x_num = atoui(x);
                string_printer(x);
                string_printer("\n");

                string_printer("Please set y_top address: ");
                string_scanner(y_top);
                y_top_num = atoui(y_top);
                string_printer(y_top);
                string_printer("\n");

                string_printer("Please set y_bottom address: ");
                string_scanner(y_bottom);
                y_bottom_num = atoui(y_bottom);
                string_printer(y_bottom);
                string_printer("\n");

                string_printer("Please set the color: ");
                string_scanner(color);
                color_num = atoui(color);
                string_printer(color);
                string_printer("\n");

                draw_vline(x_num, y_top_num, y_bottom_num, color_num);
                
                string_printer("Position (");
                string_printer(x);
                string_printer(", ");
                string_printer(y_top);
                string_printer(") to (");
                string_printer(x);
                string_printer(", ");
                string_printer(y_bottom);
                string_printer(") is painted to ");
                string_printer(color);
                string_printer("!\n\n");
                break;
            }
                
            case (4): {
                char y[5];
                char x_left[5];
                char x_right[5];
                char color[5];
                int y_num;
                int x_left_num;
                int x_right_num;
                int color_num;

                string_printer("Please set y address: ");
                string_scanner(y);
                y_num = atoui(y);
                string_printer(y);
                string_printer("\n");

                string_printer("Please set x_left address: ");
                string_scanner(x_left);
                x_left_num = atoui(x_left);
                string_printer(x_left);
                string_printer("\n");

                string_printer("Please set x_right address: ");
                string_scanner(x_right);
                x_right_num = atoui(x_right);
                string_printer(x_right);
                string_printer("\n");

                string_printer("Please set the color: ");
                string_scanner(color);
                color_num = atoui(color);
                string_printer(color);
                string_printer("\n");

                draw_hline(y_num, x_left_num, x_right_num, color_num);
                
                string_printer("Position (");
                string_printer(x_left);
                string_printer(", ");
                string_printer(y);
                string_printer(") to (");
                string_printer(x_right);
                string_printer(", ");
                string_printer(y);
                string_printer(") is painted to ");
                string_printer(color);
                string_printer("!\n\n");
                break;
            }
                
            case (5): {
                char x[5];
                char y[5];
                char width[5];
                char height[5];
                char color[5];
                int x_num;
                int y_num;
                int width_num;
                int height_num;
                int color_num;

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

                string_printer("Please set width: ");
                string_scanner(width);
                width_num = atoui(width);
                string_printer(width);
                string_printer("\n");

                string_printer("Please set height: ");
                string_scanner(height);
                height_num = atoui(height);
                string_printer(height);
                string_printer("\n");

                string_printer("Please set the color: ");
                string_scanner(color);
                color_num = atoui(color);
                string_printer(color);
                string_printer("\n");

                draw_rect(x_num, y_num, width_num, height_num, color_num);
                
                string_printer("Start at(");
                string_printer(x);
                string_printer(", ");
                string_printer(y);
                string_printer("), width is ");
                string_printer(width);
                string_printer(", height is ");
                string_printer(height);
                string_printer("box is drawn to ");
                string_printer(color);
                string_printer("!\n\n");
                break;
            }
                
            case (6): {
                char x[5];
                char y[5];
                char width[5];
                char height[5];
                char color[5];
                int x_num;
                int y_num;
                int width_num;
                int height_num;
                int color_num;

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

                string_printer("Please set width: ");
                string_scanner(width);
                width_num = atoui(width);
                string_printer(width);
                string_printer("\n");

                string_printer("Please set height: ");
                string_scanner(height);
                height_num = atoui(height);
                string_printer(height);
                string_printer("\n");

                string_printer("Please set the color: ");
                string_scanner(color);
                color_num = atoui(color);
                string_printer(color);
                string_printer("\n");

                fill_rect(x_num, y_num, width_num, height_num, color_num);
                
                string_printer("Start at(");
                string_printer(x);
                string_printer(", ");
                string_printer(y);
                string_printer("), width is ");
                string_printer(width);
                string_printer(", height is ");
                string_printer(height);
                string_printer("box is filled to ");
                string_printer(color);
                string_printer("!\n\n");
                break;
            }


        }
        
    }
}
