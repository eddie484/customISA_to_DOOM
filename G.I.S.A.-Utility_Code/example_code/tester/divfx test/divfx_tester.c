void uart_printer(int a);
int int_to_fx(int a);
int divfx(int a, int b);

void int_printer(int val) {
    unsigned int uval = val;
    if (val < 0) {
        uart_printer('-');
        uval = -(unsigned int)val;
    }

    int i = 0;
    char dec[10];

    do {
        dec[i++] = uval % 10 + '0';
        uval /= 10;
    } while (uval > 0);

    while (i > 0) {
        uart_printer(dec[--i]);
    }
}

void fx_printer(int fx, int precision) {
    unsigned int uval = fx;
    if (fx < 0) {
        uart_printer('-');
        uval = -(unsigned int)fx;
    }

    int fx_high = uval >> 16;
    int fx_low = uval & 65535;

    int_printer(fx_high);
    if (precision > 0) uart_printer('.');
    
    if (precision > 16) precision = 16;
    for (int i = 0; i < precision; i++) {
        fx_low *= 10;
        uart_printer((fx_low >> 16) + '0');
        fx_low &= 65535;
    }
}


void main(void) {
    int a = 5;
    int b = 2;
    int fxa = int_to_fx(a);
    int fxb = int_to_fx(b);
    fx_printer(fxa, 5);
    uart_printer('\n');
    fxa = divfx(fxa, fxb);
    fx_printer(fxa, 5);
    uart_printer('\n');
    fxa = divfx(fxa, fxb);
    fx_printer(fxa, 5);
    uart_printer('\n');
    fxa = divfx(fxa, fxb);
    fx_printer(fxa, 5);
    uart_printer('\n');
    fxa = divfx(fxa, fxb);
    fx_printer(fxa, 5);
    uart_printer('\n');
    fxa = divfx(fxa, fxb);
    fx_printer(fxa, 5);
    uart_printer('\n');
    fxa = divfx(fxa, fxb);
    fx_printer(fxa, 5);
    uart_printer('\n');
}