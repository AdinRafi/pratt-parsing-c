#include "calc.h"

float eval(TreeNode *n)
{
    if (!n->node_flag)
    {
        return n->value;
    }

    float left = eval(n->left);
    float right = eval(n->right);

    switch (n->op)
    {
    case '+':
        return left + right;
    case '-':
        return left - right;
    case 'x':
        return left * right;
    case '/':
        if (right == 0)
        {
            printf("Tidak boleh dibagi dengan 0\n");
            return 0;
        }
        return left / right;
    default:
        return 0;
    }
}

bool process(const char *string, float *result)
{
    TokenStream *ts = new_token_stream(string);
    if (!ts)
    {
        printf("Error saat tokenisasi\n");
        return false;
    }

    Token *t = peek(ts);
    TreeNode *n = expr_bp(ts, t->rbp);

    *result = eval(n);

    free(ts->tokens);
    free(ts);
    free_tree(n);

    return true;
}