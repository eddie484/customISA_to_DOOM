int int_to_fx(int a);
int divfx(int a, int b);
int mulfx(int a, int b);
int fx_to_int(int a);
int print_hdmi(int a, int b, int c);
void palette_changer(int index, int color);
int scan_uart(void);


int width = 320;
int height = 240;

int color_ground = 1;
int color_sky = 2;
int color_wall_front = 3;
int color_wall_side = 4;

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


void fws_vline_printer(int x, int wall_length, int view, int is_side) {
    int wall_half = wall_length / 2;
    int wall_top = view - wall_half;
    int wall_bottom =  wall_top + wall_length;
    
    for (int y = 0; y < wall_top; y++) {
        print_hdmi(x, y, color_sky);
    }
    
    if (is_side) {
        for (int y = wall_top; y < wall_bottom; y++) {
            print_hdmi(x, y, color_wall_side);
        }
    } else {
        for (int y = wall_top; y < wall_bottom; y++) {
            print_hdmi(x, y, color_wall_front);
        }
    }
    
    
    for (int y = wall_bottom; y < height; y++) {
        print_hdmi(x, y, color_ground);
    }
}


void main(void) {
    int x_pos = 0;

    int fx_player_pos[2] = {divfx(10, 2), divfx(10, 2) + int_to_fx(3)};
    int fx_player_step = divfx(1, 5);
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


    palette_changer(color_ground, 9127187);
    palette_changer(color_sky, 8900331);
    palette_changer(color_wall_front, 16711680);
    palette_changer(color_wall_side, 10485760);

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
            
            int is_side = 0;
            if (map[fx_to_int(fx_ray[0] - fx_x_step)][fx_to_int(fx_ray[1])] == 0) is_side = 1;

            int wall_length = fx_to_int(divfx(fx_height, fx_distance));

            fws_vline_printer(x_pos, wall_length, y_mid, is_side);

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