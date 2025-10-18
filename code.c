#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* 从 s[*idx] 开始解析一段字符串，直到遇到不配对的 ']' 或到结尾为止。
   返回解析出的子串（需 free），并把 *idx 更新到解析结束的位置 */
char *parse(const char *s, int *idx) {
    int len = strlen(s);
    char *res = malloc(1);
    res[0] = '\0';
    int cap = 1, sz = 0;          // cap 为 res 容量，sz 为已用长度（不含 '\0'）

    while (*idx < len && s[*idx] != ']') {
        if (isdigit(s[*idx])) {   // 读数字 k
            int k = 0;
            while (*idx < len && isdigit(s[*idx])) {
                k = k * 10 + (s[*idx] - '0');
                (*idx)++;
            }
            // 接下来必须是 '['
            if (s[*idx] != '[') {
                fprintf(stderr, "parse error: expected '[' after number\n");
                exit(1);
            }
            (*idx)++;             // 跳过 '['
            char *sub = parse(s, idx); // 递归解析括号内
            // 把 sub 重复 k 次拼到 res
            int sublen = strlen(sub);
            int need = sz + sublen * k + 1;
            if (need > cap) {
                cap = need * 2;
                res = realloc(res, cap);
            }
            for (int i = 0; i < k; i++) {
                memcpy(res + sz, sub, sublen);
                sz += sublen;
            }
            res[sz] = '\0';
            free(sub);
            // 此时 s[*idx] 应为 ']'，由上层处理
        } else {                  // 普通字母
            if (cap <= sz + 1) {
                cap = (sz + 2) * 2;
                res = realloc(res, cap);
            }
            res[sz++] = s[*idx];
            res[sz] = '\0';
            (*idx)++;
        }
    }
    if (*idx < len && s[*idx] == ']') (*idx)++; // 跳过配对的 ']'
    return res;
}

char *decodeString(const char *s) {
    int idx = 0;
    return parse(s, &idx);
}

/* ---------- 简单测试 ---------- */
int main() {
    char *cases[] = {
        "3[a]2[bc]",
        "3[a2[c]]",
        "2[abc]3[cd]ef",
    };
    for (int i = 0; i < 3; i++) {
        char *ans = decodeString(cases[i]);
        printf("input : %s\n", cases[i]);
        printf("output: %s\n\n", ans);
        free(ans);
    }
    return 0;
}