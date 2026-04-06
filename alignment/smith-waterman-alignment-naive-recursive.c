/*
 * ============================================================
 *  Smith-Waterman Local Alignment -- Naive Recursive
 * ============================================================
 *  Algorithm  : Smith-Waterman (1981)
 *  Type       : Local Alignment
 *  Approach   : Naive Recursion (no memoization)
 *  Complexity : Time O(3^(n*m)) | Space O(n+m) call stack
 *
 *  Recurrence:
 *    H(i,j) = max {
 *        0                            -- floor  (restart local)
 *        H(i-1, j-1) + s(a_i, b_j)  -- diagonal (match/mismatch)
 *        H(i-1, j)   + GAP           -- up       (gap in seq B)
 *        H(i,   j-1) + GAP           -- left     (gap in seq A)
 *    }
 *
 *  Base Cases:
 *    H(0, j) = 0
 *    H(i, 0) = 0
 *
 *  Key Difference from Needleman-Wunsch:
 *    - All cell values floored at 0  (no negative sub-alignments)
 *    - Traceback starts at max(H)    (not the corner)
 *    - Traceback stops when H(i,j) == 0
 *
 *  Sequences:
 *    Seq A : GATTACA
 *    Seq B : GCATGCU
 *
 *  Compile: gcc smith-waterman-alignment-naive-recursive.c -o sw_naive
 *  Run    : ./sw_naive
 * ============================================================
 * ============================================================
 */

#include <stdio.h>
#include <string.h>

#define MATCH     1
#define MISMATCH -1
#define GAP      -2
#define MAXLEN    50

/* ── helpers ─────────────────────────────────────────────── */

static int max4(int a, int b, int c, int d)
{
    int m = a;
    if (b > m) m = b;
    if (c > m) m = c;
    if (d > m) m = d;
    return m;
}

static int score(char a, char b)
{
    return (a == b) ? MATCH : MISMATCH;
}

/* ── recursive score (floored at 0) ─────────────────────── */

int rec_sw(char *s1, char *s2, int i, int j)
{
    if (i == 0 || j == 0) return 0;

    int diag = rec_sw(s1, s2, i-1, j-1) + score(s1[i-1], s2[j-1]);
    int up   = rec_sw(s1, s2, i-1, j)   + GAP;
    int left = rec_sw(s1, s2, i,   j-1) + GAP;

    return max4(0, diag, up, left);
}

/* ── recursive traceback ─────────────────────────────────── */

void print_rec_sw(char *s1, char *s2, int i, int j,
                  char *a, char *mid, char *b, int *pos)
{
    if (i == 0 || j == 0 || rec_sw(s1, s2, i, j) == 0) return;

    int cur  = rec_sw(s1, s2, i, j);
    int diag = rec_sw(s1, s2, i-1, j-1) + score(s1[i-1], s2[j-1]);
    int up   = rec_sw(s1, s2, i-1, j)   + GAP;

    if (cur == diag) {
        print_rec_sw(s1, s2, i-1, j-1, a, mid, b, pos);
        a[*pos]   = s1[i-1];
        b[*pos]   = s2[j-1];
        mid[*pos] = (s1[i-1] == s2[j-1]) ? '|' : '.';
        (*pos)++;
    } else if (cur == up) {
        print_rec_sw(s1, s2, i-1, j, a, mid, b, pos);
        a[*pos]   = s1[i-1];
        b[*pos]   = '-';
        mid[*pos] = ' ';
        (*pos)++;
    } else {
        print_rec_sw(s1, s2, i, j-1, a, mid, b, pos);
        a[*pos]   = '-';
        b[*pos]   = s2[j-1];
        mid[*pos] = ' ';
        (*pos)++;
    }
}

/* ── print matrix ────────────────────────────────────────── */

void print_matrix(char *s1, char *s2, int n, int m)
{
    printf("\n  Scoring Matrix (H):\n\n");
    printf("      ");
    printf("   -  ");
    for (int j = 0; j < m; j++) printf("   %c  ", s2[j]);
    printf("\n");

    for (int i = 0; i <= n; i++) {
        printf("  %c   ", (i == 0) ? '-' : s1[i-1]);
        for (int j = 0; j <= m; j++) {
            printf("%4d  ", rec_sw(s1, s2, i, j));
        }
        printf("\n");
    }
}

/* ── main ────────────────────────────────────────────────── */

int main(void)
{
    char *s1 = "GATTACA";
    char *s2 = "GCATGCU";
    int   n  = (int)strlen(s1);
    int   m  = (int)strlen(s2);

    /* find global maximum */
    int max_score = 0, mi = 0, mj = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int s = rec_sw(s1, s2, i, j);
            if (s > max_score) { max_score = s; mi = i; mj = j; }
        }
    }

    printf("============================================================\n");
    printf("  Smith-Waterman Local Alignment -- Naive Recursive\n");
    printf("============================================================\n");
    printf("  Seq A : %s\n", s1);
    printf("  Seq B : %s\n", s2);
    printf("  Match=%d  Mismatch=%d  Gap=%d  Floor=0\n", MATCH, MISMATCH, GAP);

    print_matrix(s1, s2, n, m);

    char a[MAXLEN] = {0}, mid[MAXLEN] = {0}, b[MAXLEN] = {0};
    int  pos = 0;
    print_rec_sw(s1, s2, mi, mj, a, mid, b, &pos);
    a[pos] = mid[pos] = b[pos] = '\0';

    printf("\n  --- METHOD 1: NAIVE RECURSIVE (LOCAL) ---\n");
    printf("  Max Score        : %d\n", max_score);
    printf("  Traceback Start  : H[%d][%d]\n\n", mi, mj);
    printf("  Seq A : %s\n", a);
    printf("          %s\n", mid);
    printf("  Seq B : %s\n", b);
    printf("============================================================\n");

    return 0;
}
