#ifndef MADI_PARSER_H
#define MADI_PARSER_H
#include "types.h"

// type
struct madi_parser {
    struct madi_common o;
    const madi_str_t *text;
    const char *err;
    ht_t *binary_ops;
    ht_t *precs;
    vec_t *token_types;
    vec_t *token_values;
    vec_t *words;
    vec_t *ops;
    vec_t *comments;
    vec_t *names;          // The variables that are there so far, from the outside to the inside. See check_hidden
    vec_t *name_lines;     // Where each of them is, or 0 for arguments
    madi_list_t *problems; // For a lenient one: the line and text of each mistake that doesn't keep it from reading on
    madi_list_t *parts;    // Everything that was read, if that's wanted. See keep_part
    uint64_t source;       // See coverage.c
    const madi_str_t *made_from; // Only while everything is read, or NULL if it's the text itself
    int text_at;
    int token_at;     // Where the token that was taken last starts
    int next_at;      // Same for the one that was read ahead, of which there's only one
    int expr_at;      // Where the expression that's being read starts
    int statement_at; // Same for the last statement outside of any { }, or -1
    int line;
    int first_line; // Of the text, or 0 for the usual 1
    int column;
    int ops_length;
    int arrow_line; // Of a type such as [Tea] -> Boolean without parentheses around it, or 0
    int func_line;  // Where the { of the function is that's read
    bool is_terminated;
    bool is_result; // Right behind ->, where a ? belongs to the type
    bool is_header; // Between { and |, if there's one. There a -> can say what the function gives
    bool is_shape;  // In the block of a type, which has no arguments. So a | there is always for types
    bool is_next_shape;
    char next_part;   // What the next expression follows, if a | in it is likely a mistake. See raise_if_loose
    char part;        // The same for the one that's read, and 0 inside of it
    bool is_lenient;  // Leaves a } without a { to whoever asked for the code
    bool is_counted;  // Whether source is wanted without MADI_COVERAGE
    bool allows_idle; // Lines can do nothing, as in old recordings. See allow_idle in old_code.madi
    const char *idle; // What's wrong with the last statement of the file if another one follows, at idle_line, or NULL
    int idle_line;
    bool is_item;      // Right inside of [ ], where a : comes after a key
    bool allows_types; // Items can have types there instead, as in old recordings. See allow_types in old_code.madi
    bool is_start;     // Nothing was read yet, and code can start with what it needs
};
struct madi_prec {
    struct madi_common o;
    int level;
    enum madi_prec_assoc { MADI_PREC_ASSOC_LEFT = 1, MADI_PREC_ASSOC_RIGHT, MADI_PREC_ASSOC_NON } assoc;
};

// ext map
void madi_parser_type_init(madi_vm_t *vm);
void madi_parser_lib_init(madi_vm_t *vm);

// new
madi_parser_t *madi_parser_new(madi_vm_t *vm);

// eval
madi_instr_t *madi_parser_parse(madi_parser_t *self, const madi_str_t *text);
madi_instr_t *madi_parser_parse_all(madi_parser_t *self, const madi_str_t *text);
madi_instr_t *madi_parser_get_more(madi_parser_t *self);
madi_str_t *madi_parser_get_rest(madi_parser_t *self);
#endif
