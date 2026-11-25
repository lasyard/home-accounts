#ifndef _HA_CSV_CSV_PARSER_H_
#define _HA_CSV_CSV_PARSER_H_

#include "column_type.h"
#include "list.h"
#include "parser_options.h"

#define MAX_LINE_LENGTH 1023

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4200)
#endif

struct record_meta {
    int cols;                      // the number of columns
    const enum column_type *types; // the types of each column, not owned
    size_t size;                   // the size of record, for malloc
    size_t offsets[0];             // offsets of each field
};

typedef struct record {
    struct list_item list; // for linking in list
    char flag;             // record flag
    void *udata;           // user data
    char data[0];
} record_t;
#ifdef _MSC_VER
#pragma warning(pop)
#endif

#define RECORD_FLAG_INVALID '\x00'
#define RECORD_FLAG_NORMAL  '\x01'
#define RECORD_FLAG_HASH    '\x02'

#define get_record(ptr) container_of(ptr, record_t, list)

#ifdef __cplusplus
extern "C" {
#endif

struct str;

struct parser {
    struct parser_options options;
    struct record_meta *meta; // the meta of record, owned
    int hash_cols;            // columns in hash line, 0 means no hash line
    int real_cols;            // the actual number of columns in the record
};

#define IGNORE_FIELD (-1)

static inline bool is_index_valid(const struct parser *parser, const record_t *record, int i)
{
    return 0 <= i && i < (record->flag == RECORD_FLAG_HASH ? parser->hash_cols : parser->meta->cols);
}

static inline void *get_field(const struct parser *parser, record_t *record, int i)
{
    const struct record_meta *rm = parser->meta;
    size_t offset = rm->offsets[i];
    return record->data + offset;
}

void *copy_by_type(enum column_type type, void *dst, const void *src);

static inline void set_field(const struct parser *parser, record_t *record, int i, const void *value)
{
    copy_by_type(parser->meta->types[i], get_field(parser, record, i), value);
}

static inline const void *get_const_field(const struct parser *parser, const record_t *record, int i)
{
    return get_field(parser, (record_t *)record, i);
}

static inline const void *copy_field(const struct parser *parser, record_t *dst, const record_t *src, int i)
{
    return copy_by_type(parser->meta->types[i], get_field(parser, dst, i), get_const_field(parser, src, i));
}

void init_parser(struct parser *parser);
void set_money_prec(struct parser *parser, int money_prec);
void release_parser(struct parser *parser);

const struct record_meta *set_parser_types(struct parser *parser, int cols, const enum column_type *types);

static inline void set_hash_cols(struct parser *parser, int hash_cols)
{
    parser->hash_cols = hash_cols;
}

record_t *new_record(const struct parser *parser);
void free_record(const struct parser *parser, record_t *record);

int *parse_titles(struct parser *parser, const char *line, const struct str *titles);
const char *parse_field(const struct parser *parser, const char *buf, record_t *record, int i);
record_t *parse_line(const struct parser *parser, const char *line, const int *mapping);
record_t *parse_hash(const struct parser *parser, const char *line, const int *mapping);
int parse_count(const char *line, char sep);
int parse_types(const char *line, char sep, enum column_type *types, int max_cols);

char *output_field(const struct parser *parser, char *buf, const record_t *record, int i);
char *output_line(const struct parser *parser, char *buf, const record_t *record);

record_t *copy_hash_fields(const struct parser *parser, record_t *dst, const record_t *src);

int read_lines(
    struct parser *parser,
    struct list_head *records,
    int (*get_line)(char *buf, size_t len, void *context),
    void *context,
    const int *mapping
);
int write_lines(
    struct parser *parser,
    const struct list_head *records,
    int (*put_line)(const char *buf, size_t len, void *context),
    void *context
);

void release_records(const struct parser *parser, struct list_head *records);

#ifdef __cplusplus
}
#endif

#endif /* _HA_CSV_CSV_PARSER_H_ */
