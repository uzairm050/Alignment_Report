/*
 * ============================================================
 *  Needleman-Wunsch Global Alignment -- Top-Down Memoization
 * ============================================================
 *  Algorithm  : Needleman-Wunsch (1970)
 *  Type       : Global Alignment
 *  Approach   : Top-Down Recursion with Memoization (memo table)
 *  Complexity : Time O(n*m) | Space O(n*m)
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
 *  Memo Table : 2D array initialized to UNSET sentinel (-999)
 *               Each subproblem computed at most once.
 *  Traceback  : Bottom-right memo[n][m] --> Top-left memo[0][0]
 *
 *  Sequences:
 *    Seq A : GATTACA
 *    Seq B : GCATGCU
 *
 *  Compile: gcc needleman-wunsch-alignment-top-down-memoization.c -o nw_memo
 *  Run    : ./nw_memo
 * ============================================================
 * ============================================================
 */

#include <stdio.h>
#include <string.h>

#define MATCH     1
#define MISMATCH -1
#define GAP      -2
#define UNSET    -999
#define MAXLEN    50

int memo[MAXLEN][MAXLEN];

/* ── helpers ─────────────────────────────────────────────── */

static int max3(int a, int b, int c)
{
    return (a >= b && a >= c) ? a : (b >= c ? b : c);
}

static int score(char a, char b)
{
    return (a == b) ? MATCH : MISMATCH;
}

/* ── top-down with memo ──────────────────────────────────── */

int top_down(char *s1, char *s2, int i, int j)
{
    if (memo[i][j] != UNSET) return memo[i][j];
    if (i == 0) return memo[i][j] = j * GAP;
    if (j == 0) return memo[i][j] = i * GAP;

    int diag = top_down(s1, s2, i-1, j-1) + score(s1[i-1], s2[j-1]);
    int up   = top_down(s1, s2, i-1, j)   + GAP;
    int left = top_down(s1, s2, i,   j-1) + GAP;

    return memo[i][j] = max3(diag, up, left);
}

/* ── print matrix ────────────────────────────────────────── */

void print_matrix(char *s1, char *s2, int n, int m)
{
    printf("\n  Scoring Matrix (D):\n\n");
    printf("      ");
    printf("   -  ");
    for (int j = 0; j < m; j++) printf("   %c  ", s2[j]);
    printf("\n");

    for (int i = 0; i <= n; i++) {
        printf("  %c   ", (i == 0) ? '-' : s1[i-1]);
        for (int j = 0; j <= m; j++) {
            printf("%4d  ", memo[i][j]);
        }
        printf("\n");
    }
}

/* ── traceback ───────────────────────────────────────────── */

void traceback(char *s1, char *s2, int n, int m,
               char *a, char *mid, char *b, int *len)
{
    int i = n, j = m, idx = 0;
    char ra[MAXLEN], rmid[MAXLEN], rb[MAXLEN];

    while (i > 0 || j > 0) {
        if (i > 0 && j > 0 &&
            memo[i][j] == memo[i-1][j-1] + score(s1[i-1], s2[j-1]))
        {
            ra[idx]   = s1[i-1];
            rb[idx]   = s2[j-1];
            rmid[idx] = (s1[i-1] == s2[j-1]) ? '|' : '.';
            i--; j--;
        }
        else if (i > 0 && memo[i][j] == memo[i-1][j] + GAP)
        {
            ra[idx]   = s1[i-1];
            rb[idx]   = '-';
            rmid[idx] = ' ';
            i--;
        }
        else
        {
            ra[idx]   = '-';
            rb[idx]   = s2[j-1];
            rmid[idx] = ' ';
            j--;
        }
        idx++;
    }

    /* reverse */
    for (int k = 0; k < idx; k++) {
        a[k]   = ra[idx-1-k];
        mid[k] = rmid[idx-1-k];
        b[k]   = rb[idx-1-k];
    }
    a[idx] = mid[idx] = b[idx] = '\0';
    *len = idx;
}

/* ── main ────────────────────────────────────────────────── */

int main(void)
{
    char *s1 = "GATTACA";
    char *s2 = "GCATGCU";
    int   n  = (int)strlen(s1);
    int   m  = (int)strlen(s2);

    /* initialise memo table */
    for (int i = 0; i < MAXLEN; i++)
        for (int j = 0; j < MAXLEN; j++)
            memo[i][j] = UNSET;

    /* fill table */
    top_down(s1, s2, n, m);

    printf("============================================================\n");
    printf("  Needleman-Wunsch Global Alignment -- Top-Down Memoization\n");
    printf("============================================================\n");
    printf("  Seq A : %s\n", s1);
    printf("  Seq B : %s\n", s2);
    printf("  Match=%d  Mismatch=%d  Gap=%d\n", MATCH, MISMATCH, GAP);

    print_matrix(s1, s2, n, m);

    char a[MAXLEN], mid[MAXLEN], b[MAXLEN];
    int  len = 0;
    traceback(s1, s2, n, m, a, mid, b, &len);

    printf("\n  --- METHOD 2: TOP-DOWN MEMOIZATION ---\n");
    printf("  Score : %d\n\n", memo[n][m]);
    printf("  Seq A : %s\n", a);
    printf("          %s\n", mid);
    printf("  Seq B : %s\n", b);
    printf("============================================================\n");

    return 0;
}
