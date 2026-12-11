#include "lexer.h"

int priority(TokenType t)
{
    switch (t)
    {
    case OP_ADD:
    case OP_SUB:
        return 10;
    case OP_MUL:
    case OP_DIV:
        return 20;
    default:
        return 0;
    }
}

/*TODO  : Tambahkan jumlah parenthesis (selesai)
        : Perbaiki pengecekan apabila token pertama bukan angka atau ( (selesai)
        : Perbaiki setiap edge-casenya (Selesai)
        : Tidak tau bagaimana tapi dari AI outputnya tidak muncul (Selesai)*/
TokenStream *new_token_stream(const char *input)
{
    TokenStream *ts = malloc(sizeof(TokenStream));

    ts->tokens = malloc(sizeof(Token) * MAX_TOKEN);
    ts->counter = 0;
    ts->pos = 0;

    int parent_counter = 0;
    bool last_value_is_num = false;

    while (*input)
    {
        if (isspace(*input))
        {
            input++;
            continue;
        }

        if (isdigit(*input))
        {
            if (last_value_is_num)
            {
                printf("Tidak bisa angka setelah angka (1 2)\n");
                goto tokenError;
            }

            int value = 0;
            while (isdigit(*input))
            {
                value = value * 10 + (*input - '0');
                input++;
            }

            ts->tokens[ts->counter++] = (Token){
                .type = NUMBER,
                .lbp = 0,
                .rbp = 0,
                .value = value};

            last_value_is_num = true;
            continue;
        }

        if (ts->counter == 0)
        {
            if (*input != '(' && !isdigit(*input))
            {
                printf("Harus dimulai dengan angka atau (\n");
                goto tokenError;
            }
        }

        if (strchr("+-x/", *input) && !last_value_is_num)
        {
            printf("Operator tidak boleh berada diawal atau setelah operator\n");
            goto tokenError;
        }

        Token tok;
        switch (*input)
        {
        case '+':
            tok.type = OP_ADD;
            break;

        case '-':
            tok.type = OP_SUB;
            break;

        case 'x':
            tok.type = OP_MUL;
            break;

        case '/':
            tok.type = OP_DIV;
            break;

        case '(':
            if (last_value_is_num)
            {
                printf("Tidak bisa angka sebelum (\n"); // Bisa dirubah nanti agar 5(2+10) jadi perkalian
                goto tokenError;
            }

            tok.type = LEFT_PAREN;
            parent_counter++;
            break;

        case ')':
            if (parent_counter <= 0 || !last_value_is_num)
            {
                printf("Tidak ditemukan ( untuk )\n");
                goto tokenError;
            }

            tok.type = RIGHT_PAREN;
            parent_counter--;
            break;

        default:
            printf("Salah input\n");
            goto tokenError;
        }

        if (tok.type == OP_ADD || tok.type == OP_SUB || tok.type == OP_MUL || tok.type == OP_DIV)
        {
            tok.lbp = priority(tok.type) + 1;
            tok.rbp = priority(tok.type);
            tok.op = *input;
            last_value_is_num = false;
        }
        else
        {
            tok.lbp = 0;
            tok.rbp = 0;
            tok.op = *input;
        }

        ts->tokens[ts->counter++] = tok;

        input++;
    }

    if (!last_value_is_num)
    {
        printf("Tidak bisa diakhiri dengan operator\n");
        goto tokenError;
    }

    if (parent_counter != 0)
    {
        printf("Tidak ditemukan ) untuk (\n");
        goto tokenError;
    }

    ts->tokens[ts->counter++] = (Token){.type = _EOF};

    return ts;

tokenError:
    free(ts->tokens);
    free(ts);
    return NULL;
}

Token *peek(TokenStream *ts)
{
    if (ts->pos >= ts->counter)
    {
        return &ts->tokens[ts->counter - 1];
    }
    return &ts->tokens[ts->pos];
}

Token *next(TokenStream *ts)
{
    if (ts->pos < ts->counter - 1)
    {
        ts->pos++;
    }

    return peek(ts);
}