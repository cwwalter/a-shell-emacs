CC = clang
CFLAGS = -D_GNU_SOURCE -Wno-macro-redefined -O1 -D_WASI_EMULATED_SIGNAL -D_WASI_EMULATED_GETPID -D_WASI_EMULATED_PROCESS_CLOCKS
LDFLAGS = -Wl,-z,stack-size=1048576 -lwasi-emulated-signal -lwasi-emulated-getpid -lwasi-emulated-process-clocks
SHIM = -I./src/wasi_shim -include wasi_shim.h
BIN_DIR = $(HOME)/Documents/bin
MG_SRCS = ./src/mg/src/syntax.c ./src/mg/src/comment.c ./src/mg/src/ansi.c ./src/mg/src/autoexec.c ./src/mg/src/autosave.c ./src/mg/src/basic.c ./src/mg/src/bell.c ./src/mg/src/buffer.c ./src/mg/src/check.c ./src/mg/src/cinfo.c ./src/mg/src/cmakemode.c ./src/mg/src/cmode.c ./src/mg/src/conflict.c ./src/mg/src/confmode.c ./src/mg/src/dabbrev.c ./src/mg/src/diffmode.c ./src/mg/src/dir.c ./src/mg/src/display.c ./src/mg/src/echo.c ./src/mg/src/editorconfig.c ./src/mg/src/extend.c ./src/mg/src/extensions.c ./src/mg/src/file.c ./src/mg/src/fileio.c ./src/mg/src/funmap.c ./src/mg/src/interpreter.c ./src/mg/src/jsonmode.c ./src/mg/src/kbd.c ./src/mg/src/keymap.c ./src/mg/src/line.c ./src/mg/src/link.c ./src/mg/src/lock.c ./src/mg/src/log.c ./src/mg/src/m4mode.c ./src/mg/src/macro.c ./src/mg/src/main.c ./src/mg/src/match.c ./src/mg/src/mdmode.c ./src/mg/src/mkmode.c ./src/mg/src/modes.c ./src/mg/src/mouse.c ./src/mg/src/outline.c ./src/mg/src/paragraph.c ./src/mg/src/paste.c ./src/mg/src/project.c ./src/mg/src/pymode.c ./src/mg/src/re_search.c ./src/mg/src/rect.c ./src/mg/src/region.c ./src/mg/src/register.c ./src/mg/src/search.c ./src/mg/src/shmode.c ./src/mg/src/textmode.c ./src/mg/src/tty.c ./src/mg/src/ttyio.c ./src/mg/src/ttykbd.c ./src/mg/src/undo.c ./src/mg/src/utf8.c ./src/mg/src/util.c ./src/mg/src/version.c ./src/mg/src/window.c ./src/mg/src/word.c ./src/mg/src/yamlmode.c ./src/mg/src/yank.c

.PHONY: all mg openemacs clean

all: openemacs mg

openemacs: $(BIN_DIR)/openemacs.wasm

mg: $(BIN_DIR)/mg.wasm

$(BIN_DIR)/openemacs.wasm: ./src/openemacs/openemacs.c ./src/wasi_shim/wasi_shim.h
	$(CC) $(CFLAGS) $(SHIM) ./src/openemacs/openemacs.c $(LDFLAGS) -o $@

$(BIN_DIR)/mg.wasm: patch $(MG_SRCS) ./src/mg/src/config.h ./src/wasi_shim/wasi_shim.h
	$(CC) $(CFLAGS) -I./src/mg/src $(SHIM) $(MG_SRCS) $(LDFLAGS) -o $@

clean:
	rm -f $(BIN_DIR)/openemacs.wasm $(BIN_DIR)/mg.wasm

.PHONY: patch
patch:
	python3 -c 's=open("./src/mg/src/ansi.c").read(); s=s.replace("if (write(filedes, query, sizeof(query)) != -1 && poll(&fd, 1, 300) > 0) {","char *lr=getenv(\"LINES\"),*lc=getenv(\"COLUMNS\"); if(lr&&atoi(lr)>0) t.t_nrow=atoi(lr); if(lc&&atoi(lc)>0) t.t_ncol=atoi(lc); if (0) {"); target="vsnprintf(buf, sizeof(buf), cap, ap);"; fix="if (strstr(cap, \"%i\")) { int r = va_arg(ap, int), c = va_arg(ap, int); va_end(ap); return tgoto(cap, c, r); } "+target; s=(s if "wasi_tparm" in s or "strstr(cap" in s else "#include <string.h>\n"+s.replace(target,fix)); open("./src/mg/src/ansi.c","w").write(s)'
