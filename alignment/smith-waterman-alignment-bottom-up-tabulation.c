/*
 * ============================================================
 *  Smith-Waterman Local Alignment -- Bottom-Up Tabulation
 * ============================================================
 *  Algorithm  : Smith-Waterman (1981)
 *  Type       : Local Alignment
 *  Approach   : Bottom-Up Dynamic Programming (Tabulation)
 *  Complexity : Time O(n*m) | Space O(n*m)
 *
 *  Recurrence:
 *    H[i][j] = max {
 *        0                            -- floor  (restart local)
 *        H[i-1][j-1] + s(a_i, b_j)  -- diagonal (match/mismatch)
 *        H[i-1][j]   + GAP           -- up       (gap in seq B)
 *        H[i][j-1]   + GAP           -- left     (gap in seq A)
 *    }
 *
 *  Initialization:
 *    H[0][j] = 0   (first row -- all zeros)
 *    H[i][0] = 0   (first col -- all zeros)
 *
 *  Traceback : Starts at max(H) --> stops when H[i][j] == 0
 *
 *  This is the standard "production" version of Smith-Waterman
 *  and forms the basis of the BLAST local alignment heuristic.
 *
 *  Sequences:
 *    Seq A : GATTACA
 *    Seq B : GCATGCU
 *
 *  Compile: gcc smith-waterman-alignment-bottom-up-tabulation.c -o sw_dp
 *  Run    : ./sw_dp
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

/* ── build matrix ────────────────────────────────────────── */

void build_matrix(char *s1, char *s2, int n, int m,
                  int dp[][MAXLEN], int *max_score, int *mi, int *mj)
{
    /* first row and column are 0 -- local alignment */
    for (int i = 0; i <= n; i++) dp[i][0] = 0;
    for (int j = 0; j <= m; j++) dp[0][j] = 0;

    *max_score = 0; *mi = 0; *mj = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int diag = dp[i-1][j-1] + score(s1[i-1], s2[j-1]);
            int up   = dp[i-1][j]   + GAP;
            int left = dp[i][j-1]   + GAP;
            dp[i][j] = max4(0, diag, up, left);

            if (dp[i][j] > *max_score) {
                *max_score = dp[i][j];
                *mi = i; *mj = j;
            }
        }
    }
}

/* ── print matrix ────────────────────────────────────────── */

void print_matrix(char *s1, char *s2, int n, int m, int dp[][MAXLEN])
{
    printf("\n  Scoring Matrix (H):\n\n");
    printf("      ");
    printf("   -  ");
    for (int j = 0; j < m; j++) printf("   %c  ", s2[j]);
    printf("\n");

    for (int i = 0; i <= n; i++) {
        printf("  %c   ", (i == 0) ? '-' : s1[i-1]);
        for (int j = 0; j <= m; j++) {
            printf("%4d  ", dp[i][j]);
        }
        printf("\n");
    }
}

/* ── traceback ───────────────────────────────────────────── */

void traceback(char *s1, char *s2, int mi, int mj,
               int dp[][MAXLEN], char *a, char *mid, char *b)
{
    int i = mi, j = mj, idx = 0;
    char ra[MAXLEN], rmid[MAXLEN], rb[MAXLEN];

    while (i > 0 && j > 0 && dp[i][j] > 0) {
        int sc = score(s1[i-1], s2[j-1]);
        if (dp[i][j] == dp[i-1][j-1] + sc) {
            ra[idx]   = s1[i-1];
            rb[idx]   = s2[j-1];
            rmid[idx] = (s1[i-1] == s2[j-1]) ? '|' : '.';
            i--; j--;
        } else if (dp[i][j] == dp[i-1][j] + GAP) {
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

    /* reverse into output buffers */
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
    int   dp[MAXLEN][MAXLEN];
    int   max_score, mi, mj;

    build_matrix(s1, s2, n, m, dp, &max_score, &mi, &mj);

    printf("============================================================\n");
    printf("  Smith-Waterman Local Alignment -- Bottom-Up Tabulation\n");
    printf("============================================================\n");
    printf("  Seq A : %s\n", s1);
    printf("  Seq B : %s\n", s2);
    printf("  Match=%d  Mismatch=%d  Gap=%d  Floor=0\n", MATCH, MISMATCH, GAP);

    print_matrix(s1, s2, n, m, dp);

    char a[MAXLEN], mid[MAXLEN], b[MAXLEN];
    traceback(s1, s2, mi, mj, dp, a, mid, b);

    printf("\n  --- METHOD 3: BOTTOM-UP TABULATION (LOCAL) ---\n");
    printf("  Max Score        : %d\n", max_score);
    printf("  Traceback Start  : H[%d][%d]\n\n", mi, mj);
    printf("  Seq A : %s\n", a);
    printf("          %s\n", mid);
    printf("  Seq B : %s\n", b);
    printf("============================================================\n");

    return 0;
}
