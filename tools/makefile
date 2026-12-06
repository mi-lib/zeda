include ../libinfo
include ../config

BINDIR=$(PREFIX)/bin

INSTALL=install -m 755
UNINSTALL=rm -f

LINK=-l$(PROJNAME)
LINKCPP=-l$(PROJNAME)_cpp
CONFIGTOOL=$(shell echo ${PROJNAME} | sed 's/_/-/g')-config

include config.tools

CONFIGGEN=zeda-config-gen
TOOLS=zeda-chkdep zeda-autotest zeda-makefile-gen zeda-deb-gen $(CONFIGGEN) $(CONFIGTOOL)

# a configuration tool for examples to refer to the library and the headers in this source tree.
ROOTDIR=$(abspath $(CURDIR)/..)
LOCALDIR=local
LOCALCONFIGTOOL=$(LOCALDIR)/$(CONFIGTOOL)
ifeq ($(shell uname -s),Linux)
	LOCALRPATH=-Wl,--disable-new-dtags -Wl,-rpath,$(ROOTDIR)/lib
endif

# the values in config.tools are passed to zeda-config-gen as they are (in single quotes),
# so that commands in them are executed when the configuration tools run.
# the configuration tools are regenerated when the version, the dependency or the configuration changes.
CONFIGDEP=../libinfo ../config config.tools $(CONFIGGEN)

#####################################################################
all: $(CONFIGTOOL) $(LOCALCONFIGTOOL)

$(CONFIGTOOL): $(CONFIGDEP)
	@echo " GENERATE	" $@
	-@rm -f $@
	@./$(CONFIGGEN) -I '$(INCLUDE)' -L '$(LIB)' -D '$(DEF)' -l '$(LINK)' -lcpp '$(LINKCPP)' -v $(VERSION) > $@
$(LOCALCONFIGTOOL): $(CONFIGDEP)
	@echo " GENERATE	" $@
	@mkdir -p $(LOCALDIR)
	-@rm -f $@
	@./$(CONFIGGEN) -I '-I$(ROOTDIR)/include $(INCLUDE)' -L '-L$(ROOTDIR)/lib $(LOCALRPATH) $(LIB)' -D '$(DEF)' -l '$(LINK)' -lcpp '$(LINKCPP)' -v $(VERSION) > $@
	@chmod 755 $@
install: $(TOOLS)
	@echo " INSTALL	" $^
	@$(INSTALL) $^ $(BINDIR)
uninstall:
	@echo " UNINSTALL	" $(TOOLS)
	@cd $(BINDIR); $(UNINSTALL) $(TOOLS)
clean:
	@echo " CLEAN"
	-@rm -f *.o *~ core $(CONFIGTOOL)
	-@rm -rf $(LOCALDIR)
