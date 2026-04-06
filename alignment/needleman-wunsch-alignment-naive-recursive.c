/*
 * ============================================================
 *  Needleman-Wunsch Global Alignment -- Naive Recursive
 * ============================================================
 *  Algorithm  : Needleman-Wunsch (1970)
 *  Type       : Global Alignment
 *  Approach   : Naive Recursion (no memoization)
 *  Complexity : Time O(3^(n+m)) | Space O(n+m) call stack
 *
 *  Recurrence:
 *    F(i,j) = max {
 *        F(i-1, j-1) + s(a_i, b_j)   -- diagonal (match/mismatch)
 *        F(i-1, j)   + GAP            -- up       (gap in seq B)
 *        F(i,   j-1) + GAP            -- left     (gap in seq A)
 *    }
 *
 *  Base Cases:
 *    F(0, j) = j * GAP
 *    F(i, 0) = i * GAP
 *
 *  Traceback : Bottom-right F(n,m) --> Top-left F(0,0)
 *
 *  Sequences:
 *    Seq A : GATTACA
 *    Seq B : GCATGCU
 *
 *  Compile: gcc needleman-wunsch-alignment-naive-recursive.c -o nw_naive
 *  Run    : ./nw_naive
 * ============================================================
 * ============================================================
 */

#include <stdio.h>
#include <string.h>

#define MATCH     1
#define MISMATCH -1
#define GAP      -2

/* ── helpers ─────────────────────────────────────────────── */

static int max3(int a, int b, int c)
{
    return (a >= b && a >= c) ? a : (b >= c ? b : c);
}

static int score(char a, char b)
{
    return (a == b) ? MATCH : MISMATCH;
}

/* ── recursive score ─────────────────────────────────────── */

int rec_score(char *s1, char *s2, int i, int j)
{
    if (i == 0) return j * GAP;
    if (j == 0) return i * GAP;

    int diag = rec_score(s1, s2, i - 1, j - 1) + score(s1[i-1], s2[j-1]);
    int up   = rec_score(s1, s2, i - 1, j)     + GAP;
    int left = rec_score(s1, s2, i,     j - 1) + GAP;

    return max3(diag, up, left);
}

/* ── recursive traceback ─────────────────────────────────── */

void print_rec(char *s1, char *s2, int i, int j,
               char *a, char *mid, char *b, int *pos)
{
    if (i == 0 && j == 0) return;

    int cur = rec_score(s1, s2, i, j);

    if (i > 0 && j > 0 &&
        cur == rec_score(s1, s2, i-1, j-1) + score(s1[i-1], s2[j-1]))
    {
        print_rec(s1, s2, i-1, j-1, a, mid, b, pos);
        a[*pos]   = s1[i-1];
        b[*pos]   = s2[j-1];
        mid[*pos] = (s1[i-1] == s2[j-1]) ? '|' : '.';
        (*pos)++;
    }
    else if (i > 0 && cur == rec_score(s1, s2, i-1, j) + GAP)
    {
        print_rec(s1, s2, i-1, j, a, mid, b, pos);
        a[*pos]   = s1[i-1];
        b[*pos]   = '-';
        mid[*pos] = ' ';
        (*pos)++;
    }
    else
    {
        print_rec(s1, s2, i, j-1, a, mid, b, pos);
        a[*pos]   = '-';
        b[*pos]   = s2[j-1];
        mid[*pos] = ' ';
        (*pos)++;
    }
}

/* ── print matrix ────────────────────────────────────────── */

void print_matrix(char *s1, char *s2, int n, int m)
{
    /* recompute for display */
    printf("\n  Scoring Matrix (D):\n\n");
    printf("      ");
    printf("   -  ");
    for (int j = 0; j < m; j++) printf("   %c  ", s2[j]);
    printf("\n");

    for (int i = 0; i <= n; i++) {
        printf("  %c   ", (i == 0) ? '-' : s1[i-1]);
        for (int j = 0; j <= m; j++) {
            printf("%4d  ", rec_score(s1, s2, i, j));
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

    printf("============================================================\n");
    printf("  Needleman-Wunsch Global Alignment -- Naive Recursive\n");
    printf("============================================================\n");
    printf("  Seq A : %s\n", s1);
    printf("  Seq B : %s\n", s2);
    printf("  Match=%d  Mismatch=%d  Gap=%d\n", MATCH, MISMATCH, GAP);

    /* NOTE: matrix print is expensive for long sequences (exponential) */
    print_matrix(s1, s2, n, m);

    char a[50] = {0}, mid[50] = {0}, b[50] = {0};
    int  pos = 0;
    print_rec(s1, s2, n, m, a, mid, b, &pos);

    printf("\n  --- METHOD 1: NAIVE RECURSIVE ---\n");
    printf("  Score : %d\n\n", rec_score(s1, s2, n, m));
    printf("  Seq A : %s\n", a);
    printf("          %s\n", mid);
    printf("  Seq B : %s\n", b);
    printf("============================================================\n");

    return 0;
}
