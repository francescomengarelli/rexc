#ifndef SOURCE_H
#define SOURCE_H

typedef struct source_s source_s;

int source_create(const char *path, source_s **out_source);

const char *source_get_buf(const source_s *source);
const char *source_get_path(const source_s *source);

void source_delete(source_s **source);

#endif // !SOURCE_H
