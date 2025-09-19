MAKEFLAGS += --no-print-directory

all :
	@$(MAKE) -C ./backend
	@$(MAKE) -C ./gui/qt6

install : all
	@echo "Установка программы в кталог"

uninstall :
	@echo "Удаление программы из каталога "

clean :
	@-$(MAKE) -C ./backend clean
	@$(MAKE) -C ./gui/qt6 clean

dvi :
	@echo "Документация"

dist :
	@echo "Создать архив с исходниками"

tests :
	@echo "Запуск юнит текстов с отчетом о покрытии"













