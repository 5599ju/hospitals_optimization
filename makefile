CC=gcc
CFLAGS=-Wall -ansi -Ofast -fopenmp `pkg-config --cflags MLV`
LDFLAGS=-fopenmp `pkg-config --libs-only-other --libs-only-L MLV`
LDLIBS=`pkg-config --libs-only-l MLV`

SRCDIR=./src
BUILDDIR=./build
SOURCES=$(wildcard $(SRCDIR)/*.c)
OBJS=$(patsubst $(SRCDIR)/%.c,$(BUILDDIR)/%.o,$(SOURCES))

.PHONY: clean start

# Executable final 
$(BUILDDIR)/hopitaux: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS) $(LDLIBS)
 
# Fichier compilé 
$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Creation de répertoire si manquand
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# Clean des fichier compilé
clean:
	rm -f $(BUILDDIR)/*.o $(BUILDDIR)/hopitaux *~

# Execution du code avec la grille par défaut 
start: ./build/hopitaux
	./build/hopitaux 
