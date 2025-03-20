#include <unistd.h>
#include <stdarg.h>

void ft_putchar(int c, int *l)
{
    if(*l == -1)
        return;
    if(write(1,&c,1) == -1)
    {
        *l = -1;
        return;
    }
    (*l)++;
}

void ft_putstr(const char *s, int *l)
{
    if(!s)
    {
        ft_putstr("(null)", l);
        return;
    }
    while(*s)
        ft_putchar(*s++,l);
}

void ft_putnbr(int nb, int *l)
{
    if(nb == -2147483648)
    {
        ft_putstr("-2147483648",l);
        return;
    }
    if(nb < 0)
    {
        ft_putchar('-',l);
        nb = -nb;
    }
    if(nb >= 10)
        ft_putnbr(nb / 10 ,l);
    ft_putchar((nb % 10) + '0' , l);
}

void ft_puthex(unsigned int nb, char *hex,int *l)
{
    if(nb >= 16)
        ft_puthex(nb / 16, hex, l);
    ft_putchar(hex[nb % 16] , l);
}

int ft_printf(const char *fmt, ...)
{
    int l = 0;
    va_list args;
    va_start (args, fmt);

    while(*fmt && l != -1)
    {
        if(*fmt == '%' && (*(fmt + 1) == 'd' || *(fmt + 1) == 's' || *(fmt + 1) == 'x' || *(fmt + 1) == '%'))
        {
            fmt++;
            if(*fmt == 's')
                ft_putstr(va_arg(args,char *), &l);
            if(*fmt == 'd')
                ft_putnbr(va_arg(args, int), &l);
            if(*fmt == 'x')
                ft_puthex(va_arg(args, unsigned int),"0123456789abcdef", &l);
            else if(*fmt == '%')
                ft_putchar('%', &l);
        }
        else
            ft_putchar(*fmt , &l);
        fmt++;
    }
    va_end(args);
    return (l);
}
///////////////////////
#include <stdio.h>
#include <limits.h>
int main(void)
{
    int count;
    count = printf("%s : %s\n", "abc", "");
    printf("count = %d\n", count);
    count = ft_printf("%s : %s\n", "abc", "");
    printf("count = %d\n", count);

    count = printf("%d : %d\n", 42, 42);
    printf("count = %d\n", count);
    count = ft_printf("%d : %d\n", 42, 42);
    printf("count = %d\n", count);

    count = printf("%x : %x : %x \n", INT_MIN, INT_MAX, UINT_MAX);
    printf("count = %d\n", count);
    count = ft_printf("%x : %x : %x \n", INT_MIN, INT_MAX, UINT_MAX);
    printf("count = %d\n", count);

    printf("%%%s%%%d%%%x %%%s%%%d%%%x %%%s%%%d%%%x %%\n", "42", 42, 42 ,"-42", -42, -42 ,"0", 0, 0);
    ft_printf("%%%s%%%d%%%x %%%s%%%d%%%x %%%s%%%d%%%x %%\n", "42", 42, 42 ,"-42", -42, -42 ,"0", 0, 0);
    return 0;
}
