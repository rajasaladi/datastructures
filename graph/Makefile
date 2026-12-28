include ../common.mk

graph.o: $(OBJDIR) $(SRCDIR)/graph.c $(INCDIR)/graph.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/graph.o $(SRCDIR)/graph.c

gheap.o: $(OBJDIR) $(SRCDIR)/gheap.c $(SRCDIR)/gheap.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/gheap.o $(SRCDIR)/gheap.c

libgraph.a: $(LIBDIR) graph.o gheap.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libgraph.a $(OBJDIR)/graph.o $(OBJDIR)/gheap.o

graph_test.o: $(OBJDIR) $(SRCDIR)/graph_test.c $(INCDIR)/graph.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/graph_test.o $(SRCDIR)/graph_test.c

graph_test: $(BINDIR) graph.o graph_test.o gheap.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/graph_test $(OBJDIR)/graph.o $(OBJDIR)/gheap.o $(OBJDIR)/graph_test.o -L$(LIBDIR) -lqueue -lstack -ldisjset

libs: libgraph.a

all: libs graph_test
	@echo "Build successful!!"

test: all
	@../scripts/run_tests.sh \
		"Graph:$(BINDIR)/graph_test"

clean:
	$(RMDIR) $(OBJDIR)
	$(RMDIR) $(BINDIR)
	$(RM) $(LIBDIR)/libgraph.a
	@echo "Clean!!"
