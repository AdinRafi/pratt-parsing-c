#ifndef LEXER_H
#define LEXER_H

#define MAX_TOKEN 24
#define MAX_INPUT 256
#include <stdint.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

typedef enum
{
    NUMBER,
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    LEFT_PAREN,
    RIGHT_PAREN,
    _EOF
} TokenType; // Jenis input operator atau angka

typedef struct TokenNode
{
    TokenType type;
    int lbp;
    int rbp;
    union
    {
        char op;
        int value;
    };

} Token; // Setiap input pada string

typedef struct
{
    Token *tokens;
    size_t counter;
    size_t pos;
} TokenStream; // Mengatasi string input

int priority(TokenType t);

TokenStream *new_token_stream(const char *input);
Token *peek(TokenStream *ts);
Token *next(TokenStream *ts);

#endif