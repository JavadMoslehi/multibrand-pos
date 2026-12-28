$(NAME).elf: $(OBJ) .\Makefile
	$(LINK) -o "$(LOCOBJ)\$(NAME).elf" $(OBJ) $(LIBS)
	"$(READ_TOOL)" -a "$(LOCOBJ)\$(NAME).elf" > "$(LOCOBJ)\$(NAME).sys"
	"$(DUMP_TOOL)" -D -S "$(LOCOBJ)\$(NAME).elf" > "$(LOCOBJ)\$(NAME).dasm"
	elftobin "$(LOCOBJ)\$(NAME).elf" "$(LOCOBJ)\$(NAME)($(VERSION)).bin" $(BIN_TYPE)
