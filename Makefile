CC = clang
CFLAGS = -Wall -Iinclude

OBJDIR = builds/objects
BINDDIR = builds

OBJ = \
	$(OBJDIR)/main.o \
	$(OBJDIR)/files.o \
	$(OBJDIR)/convert.o \
	$(OBJDIR)/errors.o \
	$(OBJDIR)/helpers.o


$(BINDDIR)/readmeParser: $(OBJ) | dirs
	$(CC) $(OBJ) -o $@

$(OBJDIR)/main.o: src/main.c include/readmeParser.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/files.o: src/files.c include/readmeParser.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/convert.o: src/convert.c include/readmeParser.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/errors.o: src/errors.c include/readmeParser.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/helpers.o: src/helpers.c include/readmeParser.h | dirs
	$(CC) $(CFLAGS) -c $< -o $@


dirs:
	mkdir -p builds/objects

clean:
	rm -rf builds
	rm *.html