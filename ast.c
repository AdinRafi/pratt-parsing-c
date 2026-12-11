#include "ast.h"

TreeNode *new_number(int value)
{
    TreeNode *n = malloc(sizeof(TreeNode));
    n->value = value;
    n->left = NULL;
    n->right = NULL;
    n->node_flag = 0;

    return n;
}

TreeNode *new_op(char op, TreeNode *left, TreeNode *right)
{
    TreeNode *n = malloc(sizeof(TreeNode));
    n->op = op;
    n->left = left;
    n->right = right;
    n->node_flag = 1;

    return n;
}

TreeNode *prefix_bp(TokenStream *ts)
{
    Token *t = peek(ts);
    if (t->type == NUMBER)
    {
        next(ts);
        return new_number(t->value);
    }

    if (t->type == LEFT_PAREN)
    {
        next(ts);
        TreeNode *n = expr_bp(ts, t->lbp);
        next(ts);
        return n;
    }

    return NULL;
}

TreeNode *infix_bp(TokenStream *ts, TreeNode *lhs)
{
    Token *t = peek(ts);
    next(ts);
    TreeNode *rhs = expr_bp(ts, t->lbp);
    return new_op(t->op, lhs, rhs);
}

TreeNode *expr_bp(TokenStream *ts, int min_bp)
{
    TreeNode *lhs = prefix_bp(ts);

    while (1)
    {
        Token *t = peek(ts);
        if (t->type == _EOF || t->type == RIGHT_PAREN)
        {
            break;
        }

        if (t->rbp < min_bp)
        {
            break;
        }

        lhs = infix_bp(ts, lhs);
    }

    return lhs;
}

void free_tree(TreeNode *n)
{
    if (!n)
        return;
    free_tree(n->left);
    free_tree(n->right);
    free(n);
}
