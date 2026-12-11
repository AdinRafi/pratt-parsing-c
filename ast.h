#ifndef AST_H
#define AST_H

#include "lexer.h"

typedef struct TreeNode
{
    struct TreeNode *right;
    struct TreeNode *left;
    int node_flag; // 1 kalau op, 0 kalau angka
    union
    {
        char op;
        int value;
    };
} TreeNode; // Mengatasi prioritas operasi

TreeNode *new_op(char op, TreeNode *left, TreeNode *right);
TreeNode *prefix_bp(TokenStream *ts);

TreeNode *prefix_bp(TokenStream *ts);
TreeNode *infix_bp(TokenStream *ts, TreeNode *lhs);
TreeNode *expr_bp(TokenStream *ts, int min_bp);

void free_tree(TreeNode *n);

#endif