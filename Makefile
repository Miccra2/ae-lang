SRCDIR  := src
OBJDIR  := build
SOURCES := $(wildcard $(SRCDIR)/*.c)
OBJECTS := $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
TARGET  := aec
DEBUG	:= aec_dbg

$(info SOURCES=$(SOURCES))
$(info OBJECTS=$(OBJECTS))

.PHONY: all run clean gdb gf2 leak sanitize $(TARGET) $(DEBUG)

all: run

run: $(TARGET)
	./$<

clean:
	rm -rf $(TARGET) $(DEBUG) $(OBJDIR)

gdb: $(DEBUG)
	gdb ./$<

gf2: $(DEBUG)
	gf2 ./$<

leak: $(DEBUG)
	valgrind ./$<

sanitize: $(SOURCES)
	clang -Wall -Wextra -ggdb -fsanitize=address $^ -o $(DEBUG)

$(TARGET): $(OBJECTS)
	cc -Wall -Wextra $^ -o $@

$(DEBUG): $(OBJECTS)
	cc -Wall -Wextra -ggdb $^ -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	cc -Wall -Wextra -ggdb -c $< -o $@

$(OBJDIR):
	mkdir -p $@
