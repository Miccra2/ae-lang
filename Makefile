SRCDIR  := src
BLDDIR  := build
OBJDIR  := $(BLDDIR)/objects
DBGDIR	:= $(BLDDIR)/debug
INCLUDE := -I$(SRCDIR)/include
SOURCES := $(wildcard $(SRCDIR)/*.c)
OBJECTS := $(SOURCES:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
DBGOBJS := $(SOURCES:$(SRCDIR)/%.c=$(DBGDIR)/%.o)
TARGET  := aec
DEBUG	:= aec_dbg

$(info SOURCES=$(SOURCES))
$(info OBJECTS=$(OBJECTS))
$(info DBGOBJS=$(DBGOBJS))

.PHONY: all clean gdb gf2 leak sanitize run

all: run

clean:
	rm -rf $(BLDDIR) $(DEBUG) $(TARGET)

gdb: $(DEBUG)
	$@ ./$<

gf2: $(DEBUG)
	$@ ./$<

leak: $(DEBUG)
	valgrind ./$<

sanitize: $(SOURCES)
	clang -Wall -Wextra -ggdb -fsanitize=address $^ -o $(DEBUG)

run: $(TARGET)
	./$<

$(DEBUG): $(DBGOBJS)
	cc -Wall -Wextra -ggdb $^ -o $@

$(DBGDIR)/%.o: $(SRCDIR)/%.c | $(DBGDIR)
	cc -Wall -Wextra -ggdb -c $(INCLUDE) $< -o $@

$(DBGDIR):
	mkdir -p $@

$(TARGET): $(OBJECTS)
	cc -Wall -Wextra $^ -o $@

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	cc -Wall -Wextra -c $(INCLUDE) $< -o $@

$(OBJDIR):
	mkdir -p $@
