include ../common.mk

binheap.o: $(OBJDIR) $(SRCDIR)/binheap.c $(INCDIR)/binheap.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/binheap.o $(SRCDIR)/binheap.c

libbinheap.a: $(LIBDIR) binheap.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libbinheap.a $(OBJDIR)/binheap.o

binheap_test.o: $(OBJDIR) $(SRCDIR)/binheap_test.c $(INCDIR)/binheap.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/binheap_test.o $(SRCDIR)/binheap_test.c

binheap_test: $(BINDIR) binheap.o binheap_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/binheap_test $(OBJDIR)/binheap*.o

libs: libbinheap.a

all: libs binheap_test
	@echo "Build successful!!"

test: all
	@../scripts/run_tests.sh \
		"Binary Heap:$(BINDIR)/binheap_test:test/bh_input15.txt"

clean:
	$(RMDIR) $(OBJDIR)
	$(RMDIR) $(BINDIR)
	$(RM) $(LIBDIR)/libbinheap.a
	@echo "Clean!!"
