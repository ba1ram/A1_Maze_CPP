
all :
	@echo "Сборка проекта, генерация исполняемого файла"

install : 
	make -C ./backend/ clean
	make -C ./backend/
	make -C ./tests/ clean
	make -C ./tests/
	./tests/tests

uninstall :
	@echo "Удаление программы из каталога "

clean :
	make -C ./backend/ clean
	make -C ./tests/ clean

dvi :
	@echo "Документация"

dist :
	@echo "Создать архив с исходниками"

tests :
	@echo "Запуск юнит текстов с отчетом о покрытии"













