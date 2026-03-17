#include <stdio.h>

int main(void) {
    int state = 1;
    int c;

    printf("input: ");

    while ((c = getchar()) != EOF) {
        switch (state) {
            case 1:
                if (c == 'a') state = 2;
                else state = 4;
                break;

            case 2:
                if (c == 'a') state = 3;
                else if (c == 'b') state = 1;
                else state = 4;
                break;

            case 3:
                printf("Correct. Final state: %d\n", state);
                goto end;   // jump out of while
                break;

            case 4:
                printf("Wrong. Final state: %d\n", state);
                goto end;   // jump out of while
                break;
        }
        printf("Current state: %d\n", state);
    }

    end:
    return 0;
}
