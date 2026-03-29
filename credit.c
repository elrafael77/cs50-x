#include <stdio.h>
#include "cs50.h"
#include <stdlib.h>
#include <string.h>

int luhns_algorithm(long n);
int count_digits(long n);
int validate_flag(long n, int d);
int invalid(void);


int main(void)
{
    long card_number = get_long("Type in the card number: ");
    luhns_algorithm(card_number);
    int i = count_digits(card_number);
    validate_flag(card_number, i);

    return 0;
}
int luhns_algorithm(long n)
//Luhn's Algorithm is an algorithm created by Hans Peter Luhn of IBM. According to Luhns's algorithm, you can determine if a credit card number is (syntactically) valid as follows: 1. Multiply every other digit by 2, starting from the number's second-to-last- digit, and then add those products' digits together; 2. Add the sum to the sum of the digits that weren't multiplied by 2; 3. If the total's last digit is 0, the number is valid.

{
    //Here we set x as (n / 10), so the number starts with the second-to-last digit.
    long x = (n / 10);
    long x2 = 0;
    long xl = (x % 10) * 2;
    if (xl >= 10)
    {
        x2 += (xl % 10);
        xl = (xl / 10);
        x2 += xl;
    }
    else
    {
        x2 += xl;
    }

    //Here we start a loop to multiply every-other-digit by 2.
    do
    {
        x = (x / 100);
        xl = (x % 10) * 2;
        if (xl >= 10)
        {
            x2 += (xl % 10);
            xl = (xl / 10);
            x2 += xl;
        }
        else
        {
            x2 += xl;
        }
    } while ((x > 0));
    
    //Here we do as we did upthere, but starting with the number's last digit. (without multiplying by 2).
    long y = n;
    long y2 = (y % 10);

    do
    {
        y2 += (y / 100) % 10;
        y = (y / 100);
    } while (y > 0);

    //Here we add the sum of the numbers that were multiplied by 2 with the sum of the numbers that weren't multiplied by 2.
    long fn = x2 + y2;

    //If the sum's last digit isn't zero the card is invalid.
    if ((fn % 10) != 0)
    {
        invalid();
    }
}

int count_digits(long n)
{
    //Since the logic of the credit cards use the number of digits and the first 2 or 1 digits of the card, we start a loop to store how many digits the card has. 
    int i = 0;
    long j = n;

    while (j > 0)
    {
        j = (j / 10);
        i++;
    }

    return i;
}

int validate_flag(long n, int d)
{
    long thirteenzeros = 10000000000000L;
    long fourteenzeros = 100000000000000L;
    long twelvezeros = 1000000000000L;
    long fifteenzeros = 1000000000000000L;

    if (d == 15 && (((n / thirteenzeros) % 100) == 34 || ((n / thirteenzeros) % 100) == 37))
    {
        printf("AMEX\n");
        return 0;
    }

    else if (d == 16 && (((n / fourteenzeros) % 100) == 51 || ((n / fourteenzeros) % 100) == 52 || ((n / fourteenzeros) % 100) == 53 || ((n / fourteenzeros) % 100) == 54 || ((n / fourteenzeros) % 100) == 55))
    {
        printf("MASTERCARD\n");
        return 0;
    }
    
    else if (d == 13 && (n / twelvezeros) % 10 == 4 || d == 16 && (n / fifteenzeros) % 10 == 4)
    {
        printf("VISA\n");
        return 0;
    }

    else
    {
        invalid();
    }
}

int invalid(void)
{
    printf("INVALID\n");
    exit(0);
    return 1;
}
