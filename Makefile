# Python + Flask makefile

VENV = .venv
VENV_PYTHON3 = $(VENV)/bin/python3

ADMIN ?= teodora.sintea:5f87061bac8d
PROGRAM ?= ./client

CC=gcc
CFLAGS=-I.

all: venv deps client

client: client.c requests.c helpers.c buffer.c parson.c
	$(CC) client.c requests.c helpers.c buffer.c parson.c -o client -Wall

venv: $(VENV_PYTHON3)
$(VENV_PYTHON3):
	python3 -m venv "$(VENV)"

deps: venv
	$(VENV_PYTHON3) -m pip install -r requirements.txt

A ?= --debug --admin "$(ADMIN)"
run:
	$(VENV_PYTHON3) checker.py $(PROGRAM) $(A)

clean:
	rm -f *.o client