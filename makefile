MAKEFILEGEN=./tools/zeda-makefile-gen
MAKEDEB=./tools/zeda-deb-gen

.PHONY: cpp doc test example

all:
	@$(MAKEFILEGEN) | make -f -
cpp:
	@$(MAKEFILEGEN) | make -f - cpp
test:
	@$(MAKEFILEGEN) | make -f - test
doc:
	@$(MAKEFILEGEN) | make -f - doc
example:
	@$(MAKEFILEGEN) | make -f - example
clean:
	@$(MAKEFILEGEN) | make -f - clean
install:
	@$(MAKEFILEGEN) | make -f - install
uninstall:
	@$(MAKEFILEGEN) | make -f - uninstall
deb:
	@$(MAKEDEB)
