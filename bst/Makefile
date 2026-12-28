include ../common.mk

bst.o: $(OBJDIR) $(SRCDIR)/bst.c $(INCDIR)/bst.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/bst.o $(SRCDIR)/bst.c

avl.o: $(OBJDIR) $(SRCDIR)/avl.c $(INCDIR)/avl.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/avl.o $(SRCDIR)/avl.c

libbst.a: $(LIBDIR) bst.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libbst.a $(OBJDIR)/bst.o

libavl.a: $(LIBDIR) avl.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libavl.a $(OBJDIR)/avl.o

bst_test.o: $(OBJDIR) $(SRCDIR)/bst_test.c $(INCDIR)/bst.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/bst_test.o $(SRCDIR)/bst_test.c

avl_test.o: $(OBJDIR) $(SRCDIR)/avl_test.c $(INCDIR)/avl.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/avl_test.o $(SRCDIR)/avl_test.c

bst_test: $(BINDIR) bst.o bst_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/bst_test $(OBJDIR)/bst.o $(OBJDIR)/bst_test.o -L$(LIBDIR) -lqueue -lstack

bst_test2: $(BINDIR) bst.o bst_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/bst_test2 $(OBJDIR)/bst.o $(OBJDIR)/bst_test.o -L$(LIBDIR) -lqueue_array -lstack_array

avl_test: $(BINDIR) avl.o avl_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/avl_test $(OBJDIR)/avl.o $(OBJDIR)/avl_test.o -L$(LIBDIR) -lqueue -lstack

avl_test2: $(BINDIR) avl.o avl_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/avl_test2 $(OBJDIR)/avl.o $(OBJDIR)/avl_test.o -L$(LIBDIR) -lqueue_array -lstack_array

libs: libbst.a libavl.a

all: libs bst_test bst_test2 avl_test avl_test2
	@echo "Build successful!!"

test: all
	@../scripts/run_tests.sh \
		"BST (linked queue/stack):$(BINDIR)/bst_test" \
		"BST (array queue/stack):$(BINDIR)/bst_test2" \
		"AVL (linked queue/stack):$(BINDIR)/avl_test" \
		"AVL (array queue/stack):$(BINDIR)/avl_test2"

clean:
	$(RMDIR) $(OBJDIR)
	$(RMDIR) $(BINDIR)
	$(RM) $(LIBDIR)/libbst.a
	$(RM) $(LIBDIR)/libavl.a
	@echo "Clean!!"
