include ../common.mk

bubblesort.o: $(OBJDIR) $(SRCDIR)/bubblesort.c $(INCDIR)/sort.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/bubblesort.o $(SRCDIR)/bubblesort.c

insertionsort.o: $(OBJDIR) $(SRCDIR)/insertionsort.c $(INCDIR)/sort.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/insertionsort.o $(SRCDIR)/insertionsort.c

selectionsort.o: $(OBJDIR) $(SRCDIR)/selectionsort.c $(INCDIR)/sort.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/selectionsort.o $(SRCDIR)/selectionsort.c

heapsort.o: $(OBJDIR) $(SRCDIR)/heapsort.c $(INCDIR)/binheap.h $(INCDIR)/sort.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/heapsort.o $(SRCDIR)/heapsort.c

mergesort.o: $(OBJDIR) $(SRCDIR)/mergesort.c $(INCDIR)/sort.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/mergesort.o $(SRCDIR)/mergesort.c

quicksort.o: $(OBJDIR) $(SRCDIR)/quicksort.c $(INCDIR)/sort.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/quicksort.o $(SRCDIR)/quicksort.c

radixsort.o: $(OBJDIR) $(SRCDIR)/radixsort.c $(INCDIR)/sort.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/radixsort.o $(SRCDIR)/radixsort.c

libsort.a: $(LIBDIR) bubblesort.o insertionsort.o selectionsort.o heapsort.o mergesort.o quicksort.o radixsort.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libsort.a $(OBJDIR)/bubblesort.o $(OBJDIR)/insertionsort.o $(OBJDIR)/selectionsort.o $(OBJDIR)/heapsort.o $(OBJDIR)/mergesort.o $(OBJDIR)/quicksort.o $(OBJDIR)/radixsort.o

sort_test.o: $(OBJDIR) $(SRCDIR)/sort_test.c $(INCDIR)/sort.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/sort_test.o $(SRCDIR)/sort_test.c

kth_largest.o: $(OBJDIR) $(SRCDIR)/kth_largest.c $(INCDIR)/sort.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/kth_largest.o $(SRCDIR)/kth_largest.c

sort_test: $(BINDIR) sort_test.o bubblesort.o insertionsort.o selectionsort.o heapsort.o mergesort.o quicksort.o radixsort.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/sort_test $(OBJDIR)/sort_test.o $(OBJDIR)/bubblesort.o $(OBJDIR)/insertionsort.o $(OBJDIR)/selectionsort.o $(OBJDIR)/heapsort.o $(OBJDIR)/mergesort.o $(OBJDIR)/quicksort.o $(OBJDIR)/radixsort.o -L$(LIBDIR) -lbinheap

kth_largest: $(BINDIR) kth_largest.o heapsort.o quicksort.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/kth_largest $(OBJDIR)/kth_largest.o $(OBJDIR)/heapsort.o $(OBJDIR)/quicksort.o -L$(LIBDIR) -lbinheap

libs: libsort.a

all: libs sort_test kth_largest
	@echo "Build successful!!"

test: all
	@../scripts/run_tests.sh \
		"Sort Algorithms:$(BINDIR)/sort_test:test/input15.txt" \
		"Kth Largest (heap/quick select):$(BINDIR)/kth_largest:test/kth_input15.txt"

clean:
	$(RMDIR) $(OBJDIR)
	$(RMDIR) $(BINDIR)
	$(RM) $(LIBDIR)/libsort.a
	@echo "Clean!!"
