#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int k; /*서열 개수*/
char input[5][76]; /*개수 최대 5, 서열 최대 글자 75*/
int len[5]; /*각 서열의 길이 정보*/
size_t total = 1; /*D 표 전체 크기*/
size_t stride[5]; /*좌표가 1 늘면 D에서 몇 칸 건너뛰는지 미리 계산*/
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
                            /*같은 위치에 같은 문자가 있는지 찾기
                            하나라도 다르면 same = 0*/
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
                            } else { /*최댓값을 찾아서 그 값으로 채우기
                                이때 최댓값은 k개 이웃 중 가장 큰 값*/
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
    size_t idx = total-1; /*D의 마지막 칸부터 시작*/
    int cols = 0; /*출력을 위해 열 개수를 반환*/

    for (i = 0; i < k; i++) {
        idxs[i] = len[i];
    }

    while (1) {
        /*종료 조건부터 설정*/
        keep = 0;
        same = 1;
        for (i = 0; i < k; i++) { 
            /*모든 idxs[i] 값이 0이 되면 break
            idxs[i] <= 0 이면 same = 0으로 둬서
            비교를 못하게 만들기*/
            if (idxs[i] > 0)  keep = 1;
            else same = 0;
        }
        
        if (!keep) break;

        /*글자가 모두 같은가?*/
        if (same) {
            ch = input[0][idxs[0]-1];
            for (i = 1; i < k; i++) {
                if (input[i][idxs[i]-1] != ch) same = 0;
            }
        }

        if (same) { /*글자가 모두 같으면*/
            for (i = 0; i < k; i++) {
                result[i][cols] = input[i][idxs[i]-1];
            }
            result[k][cols] = '*';

            for (i = 0; i < k; i++) {
                /*대각선 이동 !!*/
                idxs[i]--;
                idx -= stride[i];
            }
        } else { /*하나라도 다르면 값이 같은 이웃으로*/
            /*i가 이동할 서열 번호 찾기
            i는 찾은 서열 번호*/
            for (i = 0; i < k; i++) {
                /*i번 서열에 글자가 남아 있고
                이 칸에 있는 값을 준 이웃을 찾기*/
                if (idxs[i] > 0 && D[idx - stride[i]] == D[idx]) break;
            }

            for (j = 0; j < k; j++) {
                result[j][cols] = '-';
            }
            /*i번만 글자로 채우고*/
            result[i][cols] = input[i][idxs[i]-1];
            /*나머지는 *가 아니므로 빈칸*/
            result[k][cols] = ' ';
            /*i번 좌표만 -1*/
            idxs[i]--;
            idx -= stride[i];
        }
        cols++;
    }

    return cols;
}


int main(void) {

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

    /*결과를 바탕으로 한 글자씩 출력*/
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
