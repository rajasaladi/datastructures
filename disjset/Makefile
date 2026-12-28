include ../common.mk

disjset.o: $(OBJDIR) $(SRCDIR)/disjset.c $(INCDIR)/disjset.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/disjset.o $(SRCDIR)/disjset.c

libdisjset.a: $(LIBDIR) disjset.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libdisjset.a $(OBJDIR)/disjset.o

disjset_test.o: $(OBJDIR) $(SRCDIR)/disjset_test.c $(INCDIR)/disjset.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/disjset_test.o $(SRCDIR)/disjset_test.c

disjset_test: $(BINDIR) disjset.o disjset_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/disjset_test $(OBJDIR)/disjset.o $(OBJDIR)/disjset_test.o

libs: libdisjset.a

all: libs disjset_test
	@echo "Build successful!!"

test: all
	@../scripts/run_tests.sh \
		"Disjoint Set:$(BINDIR)/disjset_test"

clean:
	$(RMDIR) $(OBJDIR)
	$(RMDIR) $(BINDIR)
	$(RM) $(LIBDIR)/libdisjset*.a
	@echo "Clean!!"
