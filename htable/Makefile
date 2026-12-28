include ../common.mk

htable.o: $(OBJDIR) $(SRCDIR)/htable.c $(INCDIR)/htable.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/htable.o $(SRCDIR)/htable.c

libhtable.a: $(LIBDIR) htable.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libhtable.a $(OBJDIR)/htable.o

htable_test.o: $(SRCDIR)/htable_test.c $(INCDIR)/htable.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/htable_test.o $(SRCDIR)/htable_test.c

frequent.o: $(SRCDIR)/frequent.c $(INCDIR)/htable.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/frequent.o $(SRCDIR)/frequent.c

frequent_sorted.o: $(SRCDIR)/frequent_sorted.c
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/frequent_sorted.o $(SRCDIR)/frequent_sorted.c

frequent: $(BINDIR) htable.o frequent.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/frequent $(OBJDIR)/htable.o $(OBJDIR)/frequent.o

frequent_sorted: $(BINDIR) frequent_sorted.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/frequent_sorted $(OBJDIR)/frequent_sorted.o

htable_test: $(BINDIR) htable.o htable_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/htable_test $(OBJDIR)/htable*.o

libs: libhtable.a

all: libs htable_test frequent frequent_sorted
	@echo "Build successful!!"

test: all
	@../scripts/run_tests.sh \
		"Hash Table:$(BINDIR)/htable_test" \
		"Most Frequent (hash table):$(BINDIR)/frequent:test/frequent_input.txt" \
		"Most Frequent (sorted array):$(BINDIR)/frequent_sorted:test/frequent_sorted_input.txt"

clean:
	$(RMDIR) $(OBJDIR)
	$(RMDIR) $(BINDIR)
	$(RM) $(LIBDIR)/libhtable.a
	@echo "Clean!!"
