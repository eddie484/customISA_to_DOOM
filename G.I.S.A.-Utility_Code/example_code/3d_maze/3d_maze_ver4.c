int int_to_fx(int a);
int divfx(int a, int b);
int mulfx(int a, int b);
int fx_to_int(int a);
int print_hdmi(int a, int b, int c);
void palette_changer(int index, int color);
int scan_uart(void);


int width = 320;
int height = 240;

int map[10][10] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 0, 0, 0, 1, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 0, 0, 1, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};


void fws_vline_printer(int x, int wall_length, int view, int light_level) {
    int wall_half = wall_length / 2;
    int wall_top = view - wall_half;
    int wall_bottom =  wall_top + wall_length;

    if (wall_top <= 0) wall_top = 0;
    if (wall_bottom >= height) wall_bottom = height;
    
    for (int y = 0; y < wall_top; y++) {
        print_hdmi(x, y, 64 + (y >> 1));
    }
    
    for (int y = wall_top; y < wall_bottom; y++) {
        print_hdmi(x, y, light_level);
    }
    
    for (int y = wall_bottom; y < height; y++) {
        print_hdmi(x, y, 128 + ((y - 120) >> 1));
    }
}


void main(void) {
    int x_pos = 0;

    int fx_player_pos[2] = {divfx(10, 2), divfx(10, 2) + int_to_fx(3)};
    int fx_player_step = divfx(1, 10);
    int fx_step_size = 1 << 12;
    
    int d_close = 1;
    int d_far = 4;

    int x_mid = 160;
    int y_mid = 120;

    int fx_d_close = int_to_fx(d_close);
    int fx_d_far = int_to_fx(d_far);
    int fx_x_mid = int_to_fx(x_mid);
    int fx_width = int_to_fx(width);
    int fx_height = int_to_fx(height);


    for (int i = 0; i < 64; i++) {
        int r = 235 - i * 2;
        int g = 140 - (i * 3) / 2;
        int b = 115 - (i * 5) / 4;
        palette_changer(i, ((r << 16) | (g << 8) | b));
    }

    for (int i = 0; i < 64; i++) {
        int r = 90 + i * 2;
        int g = 165 + i;
        int b = 235 + (i / 4);
        palette_changer(64 + i, ((r << 16) | (g << 8) | b));
    }

    for (int i = 0; i < 64; i++) {
        int r = 75 + i;
        int g = 65 + i;
        int b = 60 + i;
        palette_changer(128 + i, ((r << 16) | (g << 8) | b));
    }
    
    

    while (1) {
        x_pos = 0;

        while (x_pos < width) {
            int fx_x_pos = int_to_fx(x_pos);

            int fx_x_step = mulfx(divfx(fx_x_pos, fx_width), (2 * fx_step_size)) - (fx_step_size);
            int fx_distance = 0;
            int fx_ray[2] = {fx_player_pos[0], fx_player_pos[1]};

            while (map[fx_to_int(fx_ray[0])][fx_to_int(fx_ray[1])] == 0) {
                fx_ray[0] += fx_x_step;
                fx_ray[1] -= fx_step_size;
                fx_distance += fx_step_size;
            }
            
            int light_level = fx_distance >> 13;
            if (map[fx_to_int(fx_ray[0] - fx_x_step)][fx_to_int(fx_ray[1])] == 0) {
                light_level += 17;
                if (light_level > 63) light_level = 63;
            } else if (light_level > 59) light_level = 59;

            

            int wall_length = fx_to_int(divfx(fx_height, fx_distance)) + 10;

            fws_vline_printer(x_pos, wall_length, y_mid, light_level);

            x_pos++;
        }

        switch(scan_uart()) {
            case ('w'): 
                if (map[fx_to_int(fx_player_pos[0])][fx_to_int(fx_player_pos[1] - fx_player_step)] == 0) fx_player_pos[1] -= fx_player_step;
                break;

            case ('a'): 
                if (map[fx_to_int(fx_player_pos[0] - fx_player_step)][fx_to_int(fx_player_pos[1])] == 0) fx_player_pos[0] -= fx_player_step;
                break;

            case ('s'): 
                if (map[fx_to_int(fx_player_pos[0])][fx_to_int(fx_player_pos[1] + fx_player_step)] == 0) fx_player_pos[1] += fx_player_step;
                break;

            case ('d'): 
                if (map[fx_to_int(fx_player_pos[0] + fx_player_step)][fx_to_int(fx_player_pos[1])] == 0) fx_player_pos[0] += fx_player_step;
                break;

        }
    }
}