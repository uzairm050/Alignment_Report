/*
 * ============================================================
 *  Smith-Waterman Local Alignment -- Top-Down Memoization
 * ============================================================
 *  Algorithm  : Smith-Waterman (1981)
 *  Type       : Local Alignment
 *  Approach   : Top-Down Recursion with Memoization (memo table)
 *  Complexity : Time O(n*m) | Space O(n*m)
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
 *  Memo Table : 2D array initialized to UNSET sentinel (-1)
 *               Each subproblem computed at most once.
 *  Traceback  : Starts at max(memo) --> stops at 0
 *
 *  Sequences:
 *    Seq A : GATTACA
 *    Seq B : GCATGCU
 *
 *  Compile: gcc smith-waterman-alignment-top-down-memoization.c -o sw_memo
 *  Run    : ./sw_memo
 * ============================================================
 * ============================================================
 */

#include <stdio.h>
#include <string.h>

#define MATCH     1
#define MISMATCH -1
#define GAP      -2
#define UNSET    -1
#define MAXLEN    50

int memo[MAXLEN][MAXLEN];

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

/* ── top-down with memo ──────────────────────────────────── */

int top_down_sw(char *s1, char *s2, int i, int j)
{
    if (i == 0 || j == 0) return memo[i][j] = 0;
    if (memo[i][j] != UNSET) return memo[i][j];

    int diag = top_down_sw(s1, s2, i-1, j-1) + score(s1[i-1], s2[j-1]);
    int up   = top_down_sw(s1, s2, i-1, j)   + GAP;
    int left = top_down_sw(s1, s2, i,   j-1) + GAP;

    return memo[i][j] = max4(0, diag, up, left);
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
            printf("%4d  ", memo[i][j]);
        }
        printf("\n");
    }
}

/* ── traceback ───────────────────────────────────────────── */

void traceback(char *s1, char *s2, int mi, int mj,
               char *a, char *mid, char *b)
{
    int i = mi, j = mj, idx = 0;
    char ra[MAXLEN], rmid[MAXLEN], rb[MAXLEN];

    while (i > 0 && j > 0 && memo[i][j] > 0) {
        int sc = score(s1[i-1], s2[j-1]);
        if (memo[i][j] == memo[i-1][j-1] + sc) {
            ra[idx]   = s1[i-1];
            rb[idx]   = s2[j-1];
            rmid[idx] = (s1[i-1] == s2[j-1]) ? '|' : '.';
            i--; j--;
        } else if (memo[i][j] == memo[i-1][j] + GAP) {
            ra[idx]   = s1[i-1];
            rb[idx]   = '-';
            rmid[idx] = ' ';
            i--;
        } else {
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
}

/* ── main ────────────────────────────────────────────────── */

int main(void)
{
    char *s1 = "GATTACA";
    char *s2 = "GCATGCU";
    int   n  = (int)strlen(s1);
    int   m  = (int)strlen(s2);

    /* initialize memo table */
    memset(memo, UNSET, sizeof(memo));

    /* fill table */
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= m; j++)
            top_down_sw(s1, s2, i, j);

    /* find max */
    int max_score = 0, mi = 0, mj = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (memo[i][j] > max_score) {
                max_score = memo[i][j]; mi = i; mj = j;
            }
        }
    }

    printf("============================================================\n");
    printf("  Smith-Waterman Local Alignment -- Top-Down Memoization\n");
    printf("============================================================\n");
    printf("  Seq A : %s\n", s1);
    printf("  Seq B : %s\n", s2);
    printf("  Match=%d  Mismatch=%d  Gap=%d  Floor=0\n", MATCH, MISMATCH, GAP);

    print_matrix(s1, s2, n, m);

    char a[MAXLEN], mid[MAXLEN], b[MAXLEN];
    traceback(s1, s2, mi, mj, a, mid, b);

    printf("\n  --- METHOD 2: TOP-DOWN MEMOIZATION (LOCAL) ---\n");
    printf("  Max Score        : %d\n", max_score);
    printf("  Traceback Start  : H[%d][%d]\n\n", mi, mj);
    printf("  Seq A : %s\n", a);
    printf("          %s\n", mid);
    printf("  Seq B : %s\n", b);
    printf("============================================================\n");

    return 0;
}
