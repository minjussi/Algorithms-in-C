#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int k; /*서열 개수*/
char input[5][76]; /*개수 최대 5, 서열 최대 글자 75*/
int len[5]; /*각 서열의 길이 정보*/
size_t total = 1; /*D 표 전체 크기*/
size_t stride[5]; /*각 서열의 시작점 표시*/
char result[6][400]; /*출력 결과 저장*/

void dp(unsigned char *D) {
    /*모든 정보 조합을 탐색 
    ex. ATGC, AAGTTC, ATGAC 있을 때
    i = 0~4(5개), j = 0~6(7개), l = 0~5(6개)
    D[0] = (0, 0, 0), ..., D[6] = (0, 1, 0), ... 
    D[42] = (1, 0, 0), ..., D[209] = (4, 6, 5)*/

    int idxs[5]; /*각 서열 index 보관 리스트*/
    size_t idx = 0; /*D 표 내부 index*/
    int i, zero, same;
    char ch;
    unsigned char max_val;

    stride[4] = 1; /*초기화*/
    for (i = 3; i >= 0; i--) {
        stride[i] = stride[i+1] * (size_t)(len[i+1]+1);
    }

    for (idxs[0] = 0; idxs[0] <= len[0]; idxs[0]++) {
        for (idxs[1] = 0; idxs[1] <= len[1]; idxs[1]++) {
            for (idxs[2] = 0; idxs[2] <= len[2]; idxs[2]++) {
                for (idxs[3] = 0; idxs[3] <= len[3]; idxs[3]++) {
                    for (idxs[4] = 0; idxs[4] <= len[4]; idxs[4]++) {
                        /*하나라도 빈 문자열 -> 0*/
                        zero = 0;
                        for (i = 0; i < k; i++) {
                            if (idxs[i] == 0) zero = 1;
                        }
                        if (zero) {
                            D[idx] = 0;
                        } else {
                            same = 1;
                            ch = input[0][idxs[0]-1];
                            for (i = 1; i < k; i++) {
                                if (input[i][idxs[i]-1] != ch) same = 0;
                            }

                            if (same) { /*대각선 좌표 구해서 그 값 + 1*/
                                size_t d = idx;
                                for (i = 0; i < k; i++) {
                                    d -= stride[i];
                                }
                                D[idx] = D[d] + 1;
                            } else {
                                max_val = 0;
                                for (i = 0; i < k; i++) {
                                    if (D[idx - stride[i]] > max_val) max_val = D[idx - stride[i]];
                                }
                                D[idx] = max_val;
                            }

                        }
                        idx++;
                    }
                }
            }
        }
    }
}

int traceback(unsigned char *D) {
    int i, j, keep, same;
    char ch;
    int idxs[5]; /*뒤에서부터 시작*/
    size_t idx = total-1;
    int cols = 0;

    for (i = 0; i < k; i++) {
        idxs[i] = len[i];
    }

    while (1) {
        /*break condition*/
        keep = 0;
        for (i = 0; i < k; i++) {
            if (idxs[i] > 0)  keep = 1;
        }
        
        if (!keep) break;

        /**/
        same = 1;
        for (i = 0; i < k; i++) {
            if (idxs[i] == 0) same = 0;
        }

        if (same) {
            ch = input[0][idxs[0]-1];

            for (i = 0; i < k; i++) {
                result[i][cols] = input[i][idxs[i]-1];
            }
            result[k][cols] = '*';

        } else {
            for (i = 0; i < k; i++) {
                if (idxs[i] > 0 && D[idx - stride[i]] == D[idx]) break;
            }

        }

        cols++;
    }

    return cols;
}


int main() {

    FILE *in, *out;

    unsigned char *D;
    int i, cols, c;
    char dollar[8];

    in = fopen("msa.in", "r");
    out = fopen("msa.out", "w");
    if (in == NULL || out == NULL) return 1;

    fscanf(in, "%d", &k);
    fscanf(in, "%s", dollar);

    for (i = 0; i < k; i++) {
        fscanf(in, "%s", input[i]);
        len[i] = strlen(input[i]);
    }

    for (i = 0; i < k; i++) {
        total *= (size_t)(len[i]+1);
    }
    
    D = (unsigned char *)malloc(total);
    if (D == NULL) return 1;

    dp(D);
    cols = traceback(D);
    for (i = 0; i <= k; i++) {
        for (c = cols-1; c >= 0; c--) {
            fputc(result[i][c], out);
        }
        fputc('\n', out);
    }

    free(D);

    fclose(in);
    fclose(out);

    return 0;
}