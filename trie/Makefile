include ../common.mk

trie.o: $(OBJDIR) $(SRCDIR)/trie.c $(INCDIR)/trie.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/trie.o $(SRCDIR)/trie.c

libtrie.a: $(LIBDIR) trie.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libtrie.a $(OBJDIR)/trie.o

trie_test.o: $(OBJDIR) $(SRCDIR)/trie_test.c $(INCDIR)/trie.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/trie_test.o $(SRCDIR)/trie_test.c

trie_test: $(BINDIR) trie.o trie_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/trie_test $(OBJDIR)/trie.o $(OBJDIR)/trie_test.o

libs: libtrie.a

all: libs trie_test
	@echo "Build successful!!"

test: all
	@../scripts/run_tests.sh \
		"Trie:$(BINDIR)/trie_test"

clean:
	$(RMDIR) $(OBJDIR)
	$(RMDIR) $(BINDIR)
	$(RM) $(LIBDIR)/libtrie.a
	@echo "Clean!!"
