CC     = gcc
CFLAGS = -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers
LIBS   = -lcurl

SRCS = main.c workspace.c ai.c progress.c ui.c engine.c \
       chapters/ch1.c chapters/ch2.c chapters/ch3.c \
       chapters/ch4.c chapters/ch5.c chapters/ch6.c chapters/ch7.c

TARGET = masterji

$(TARGET): $(SRCS) aria.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS) $(LIBS)

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/masterji

clean:
	rm -f $(TARGET)

reset:
	rm -rf ~/masterji_workspace ~/.masterji_progress
