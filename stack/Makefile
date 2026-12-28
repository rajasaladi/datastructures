include ../common.mk

stack.o: $(OBJDIR) $(SRCDIR)/stack.c $(INCDIR)/stack.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/stack.o $(SRCDIR)/stack.c

libstack.a: $(LIBDIR) stack.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libstack.a $(OBJDIR)/stack.o

stack_test.o: $(OBJDIR) $(SRCDIR)/stack_test.c $(INCDIR)/stack.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/stack_test.o $(SRCDIR)/stack_test.c

stack_test: $(BINDIR) stack.o stack_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/stack_test $(OBJDIR)/stack.o $(OBJDIR)/stack_test.o



stack_array.o: $(OBJDIR) $(SRCDIR)/stack_array.c $(INCDIR)/stack.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/stack_array.o $(SRCDIR)/stack_array.c

libstack_array.a: $(LIBDIR) stack_array.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libstack_array.a $(OBJDIR)/stack_array.o

stack_array_test: $(BINDIR) stack_array.o stack_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/stack_array_test $(OBJDIR)/stack_array.o $(OBJDIR)/stack_test.o




stack2.o: $(OBJDIR) $(SRCDIR)/stack2.c $(INCDIR)/stack2.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/stack2.o $(SRCDIR)/stack2.c

libstack2.a: $(LIBDIR) stack2.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libstack2.a $(OBJDIR)/stack2.o

stack2_test.o: $(OBJDIR) $(SRCDIR)/stack2_test.c $(INCDIR)/stack2.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/stack2_test.o $(SRCDIR)/stack2_test.c

stack2_test: $(BINDIR) stack.o stack2_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/stack2_test $(OBJDIR)/stack2.o $(OBJDIR)/stack2_test.o




check_paranthesis.o: $(OBJDIR) $(SRCDIR)/check_paranthesis.c $(INCDIR)/stack.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/check_paranthesis.o $(SRCDIR)/check_paranthesis.c

check_paranthesis: $(BINDIR) stack.o check_paranthesis.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/check_paranthesis $(OBJDIR)/stack.o $(OBJDIR)/check_paranthesis.o

check_paranthesis2: $(BINDIR) stack_array.o check_paranthesis.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/check_paranthesis2 $(OBJDIR)/stack_array.o $(OBJDIR)/check_paranthesis.o

libs: libstack.a libstack2.a libstack_array.a

all: libs stack_test stack2_test stack_array_test check_paranthesis check_paranthesis2
	@echo "Build successful!!"

test: all
	@../scripts/run_tests.sh \
		"Stack (linked list):$(BINDIR)/stack_test" \
		"Stack (array):$(BINDIR)/stack_array_test" \
		"Stack2 (linked list):$(BINDIR)/stack2_test" \
		"Check Parentheses (linked list):$(BINDIR)/check_paranthesis:test/paren_balanced.txt" \
		"Check Parentheses (array):$(BINDIR)/check_paranthesis2:test/paren_balanced.txt"

clean:
	$(RMDIR) $(OBJDIR)
	$(RMDIR) $(BINDIR)
	$(RM) $(LIBDIR)/libstack*.a
	@echo "Clean!!"
