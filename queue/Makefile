include ../common.mk

queue.o: $(OBJDIR) $(SRCDIR)/queue.c $(INCDIR)/queue.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/queue.o $(SRCDIR)/queue.c

libqueue.a: $(LIBDIR) queue.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libqueue.a $(OBJDIR)/queue.o

queue_array.o: $(OBJDIR) $(SRCDIR)/queue_array.c $(INCDIR)/queue.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/queue_array.o $(SRCDIR)/queue_array.c

libqueue_array.a: $(LIBDIR) queue_array.o
	$(AR) $(ARFLAGS) $(LIBDIR)/libqueue_array.a $(OBJDIR)/queue_array.o

queue_test.o: $(OBJDIR) $(SRCDIR)/queue_test.c $(INCDIR)/queue.h
	$(CC) $(CFLAGS) $(DFLAGS) $(INC) -o $(OBJDIR)/queue_test.o $(SRCDIR)/queue_test.c

queue_test: $(BINDIR) queue.o queue_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/queue_test $(OBJDIR)/queue.o $(OBJDIR)/queue_test.o

queue_test2: $(BINDIR) queue_array.o queue_test.o
	$(CC) $(LDFLAGS) -o $(BINDIR)/queue_test2 $(OBJDIR)/queue_array.o $(OBJDIR)/queue_test.o

libs: libqueue.a libqueue_array.a

all: libs queue_test queue_test2
	@echo "Build successful!!"

test: all
	@../scripts/run_tests.sh \
		"Queue (linked list):$(BINDIR)/queue_test" \
		"Queue (array):$(BINDIR)/queue_test2"

clean:
	$(RMDIR) $(OBJDIR)
	$(RMDIR) $(BINDIR)
	$(RM) $(LIBDIR)/libqueue*.a
	@echo "Clean!!"
