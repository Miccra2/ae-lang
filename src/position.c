#include "position.h"

size_t position_length(Position position) {
    return position.end - position.begin;
}

size_t position_column(Position position) {
    return position.begin - position.offset + 1;
}

char *position_to_string(Position position) {
    return strndup(position.begin, position_length(position));
}
