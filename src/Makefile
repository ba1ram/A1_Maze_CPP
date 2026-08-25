.PHONY: tests
MAKEFLAGS += --no-print-directory

PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin
LIBDIR = $(PREFIX)/lib
INCDIR = $(PREFIX)/include

all:
	@$(MAKE) -C ./backend
	@$(MAKE) -C ./gui/qt6
	@$(MAKE) -C ./server/

install: all
	mkdir -p $(DESTDIR)$(BINDIR)
	mkdir -p $(DESTDIR)$(LIBDIR)
	mkdir -p $(DESTDIR)$(INCDIR)
	cp ./backend/liba1_maze.a $(DESTDIR)$(LIBDIR)/
	cp ./backend/A1_Maze.h $(DESTDIR)$(INCDIR)/
	cp ./gui/qt6/Maze $(DESTDIR)$(BINDIR)/

uninstall:
	rm -f $(DESTDIR)$(LIBDIR)/liba1_maze.a
	rm -f $(DESTDIR)$(INCDIR)/A1_Maze.h
	rm -f $(DESTDIR)$(BINDIR)/Maze

clean :
	@-$(MAKE) -C ./backend clean
	@$(MAKE) -C ./gui/qt6 clean
	@$(MAKE) -C ./server clean
	@$(MAKE) -C ./tests clean

dvi :
	@if [ -f Doxyfile ]; then \
		echo "Генерируем документацию через Doxygen..."; \
		doxygen Doxyfile; \
		echo "Документация сгенерирована в папке docs/"; \
	else \
		echo "Файл Doxyfile не найден! Создайте его командой: doxygen -g Doxyfile"; \
	fi

dist : clean
	@tar czf A1_Maze_CPP.tar.gz \
	    backend \
		gui \
	    Makefile \
		Doxyfile \
	    tests 

tests :
	@$(MAKE) -C ./backend coverage
	@$(MAKE) -C ./tests coverage














