#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int k; /*서열 개수*/
char input[5][76]; /*개수 최대 5, 서열 최대 글자 75*/
int len[5]; /*각 서열의 길이 정보*/

void dp(unsigned char *D) {

}

int traceback(unsigned char *D) {

}


int main() {

    FILE *in, *out;
    unsigned char *D;
    int cols;
    size_t total = 1;
    char dollar[8];

    in = fopen("msa.in", "r");
    out = fopen("msa.out", "w");
    if (in == NULL || out == NULL) return 1;

    fscanf(in, "%d", &k);
    fscanf(in, "%s", dollar);

    for (int i = 0; i < k; i++) {
        fscanf(in, "%s", input[i]);
        len[i] = strlen(input[i]);
    }

    for (int i = 0; i < k; i++) {
        total *= (size_t)(len[i]+1);
    }
    
    D = (unsigned char *)malloc(total);
    dp(D);
    cols = traceback(D);
    fprintf(out, "");

    free(D);

    fclose(in);
    fclose(out);

    return 0;
}