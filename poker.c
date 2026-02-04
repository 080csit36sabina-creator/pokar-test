#include <stdio.h>
#include <math.h>

int main()
{
    int m, i, j, k, l, t, tmp;
    int X[1000], O[5] = {0}, E[5], d[4];
    float p[5] = {0.001, 0.504, 0.036, 0.432, 0.027}, tmpp, Xo = 0, Xt = 9.49;
    char class[5][20] = {{"All same"}, {"All Different"}, {"Three of a kind"}, {"One Pair"}, {"Two Pairs"}};
    FILE *fp;

    // Open file
    fp = fopen("poker.txt", "w");
    if(fp == NULL)
    {
        printf("File could not be created.\n");
        return 1;
    }

    // Ask for seeds and modulus
    printf("Enter any two seed values: ");
    scanf("%d %d", &X[0], &X[1]);
    printf("Enter modulus operator: ");
    scanf("%d", &m);

    // Scale seeds to 4-digit numbers
    X[0] = 1000 + (X[0] % 9000);
    X[1] = 1000 + (X[1] % 9000);

    // Generate 1000 numbers in 4-digit range
    for(i = 2; i < 1000; i++)
    {
        X[i] = (X[i-1] + X[i-2]) % m;
        X[i] = 1000 + (X[i] % 9000);  // ensure 4-digit number
    }

    // Print numbers with spaces (10 per line)
    printf("\nGenerated numbers:\n");
    for(i = 0; i < 1000; i++)
    {
        printf("%5d ", X[i]);
        fprintf(fp, "%5d ", X[i]);
        if((i+1)%10 == 0)
        {
            printf("\n");
            fprintf(fp, "\n");
        }
    }

    // Expected frequencies
    for(i = 0; i < 5; i++)
        E[i] = 1000 * p[i];

    // Poker hand classification
    for(i = 0; i < 1000; i++)
    {
        tmp = X[i];
        for(j = 0; j < 4; j++)
        {
            d[j] = tmp % 10;
            tmp /= 10;
        }

        // Sort digits
        for(k = 0; k < 4; k++)
            for(l = k+1; l < 4; l++)
                if(d[k] > d[l])
                {
                    t = d[k]; d[k] = d[l]; d[l] = t;
                }

        // Classify hands
        if(d[0]==d[1] && d[1]==d[2] && d[2]==d[3])
            O[0]++;
        else if(d[0]!=d[1] && d[1]!=d[2] && d[2]!=d[3])
            O[1]++;
        else if((d[0]==d[1] && d[1]==d[2]) || (d[1]==d[2] && d[2]==d[3]))
            O[2]++;
        else if(d[0]==d[1] && d[2]==d[3])
            O[4]++;
        else
            O[3]++;
    }

    // Chi-square table
    printf("\n\nSN\tClass\t\tO[i]\tE[i]\t((O[i]-E[i])^2)/E[i]\n");
    fprintf(fp, "\n\nSN\tClass\t\tO[i]\tE[i]\t((O[i]-E[i])^2)/E[i]\n");

    for(i = 0; i < 5; i++)
    {
        if(E[i] != 0)
            tmpp = pow(O[i]-E[i], 2)/E[i];
        else
            tmpp = 0;

        printf("%d\t%-15s\t%d\t%d\t\t%.2f\n", i+1, class[i], O[i], E[i], tmpp);
        fprintf(fp, "%d\t%-15s\t%d\t%d\t\t%.2f\n", i+1, class[i], O[i], E[i], tmpp);
        Xo += tmpp;
    }

    printf("\nXo=%.2f\tXt=%.2f\n", Xo, Xt);
    fprintf(fp, "\nXo=%.2f\tXt=%.2f\n", Xo, Xt);

    if(Xo <= Xt)
    {
        printf("Generated numbers are Independent\n");
        fprintf(fp, "Generated numbers are Independent\n");
    }
    else
    {
        printf("Generated numbers are not Independent\n");
        fprintf(fp, "Generated numbers are not Independent\n");
    }

    fclose(fp);
    return 0;
}
