# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ple-stra <ple-stra@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/01/29 15:36:23 by ple-stra          #+#    #+#              #
#    Updated: 2025/11/14 16:06:29 by ple-stra         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		:= main

PORT		:= /dev/ttyUSB0
F_CPU		:= 16000000UL
BAUDRATE	:= 115200

SRCS_DIR	:= srcs
SRCS		:= $(addsuffix .c, \
	main \
	timer_utils \
	uart_utils \
 )
BUILD_DIR	:= build
BINFILE		:= $(BUILD_DIR)/$(NAME).bin
HEXFILE		:= $(BUILD_DIR)/$(NAME).hex
OBJS_DIR	:= $(BUILD_DIR)/objs
OBJS		:= $(addprefix $(OBJS_DIR)/, $(SRCS:.c=.o))
INC			:= -I./includes

CC			:= avr-gcc
CFLAGS		:= -Wall -Wextra
CFLAGS		+= -Os
CFLAGS		+= -mmcu=atmega328p
CFLAGS		+= -D F_CPU=$(F_CPU) -D UART_BAUDRATE=$(BAUDRATE)

ifeq (release, $(filter release,$(MAKECMDGOALS)))
	CFLAGS	+= -O3
endif
ifneq (nWerror, $(filter nWerror,$(MAKECMDGOALS)))
	CFLAGS	+= -Werror
endif
ifeq (sanitize, $(filter sanitize,$(MAKECMDGOALS)))
	CFLAGS 	+= -fsanitize=address
endif
ifeq (g3, $(filter g3,$(MAKECMDGOALS)))
	CFLAGS 	+= -g3
endif
ifeq (debug, $(filter debug,$(MAKECMDGOALS)))
	CFLAGS	+= -D KDEBUG=1
endif
LFLAGS		:=
DEPDIR		:= $(BUILD_DIR)/deps
DEPFLAGS	= -MT $@ -MMD -MP -MF $(DEPDIR)/$*.d
DEPFILES 	:= $(SRCS:%.c=$(DEPDIR)/%.d)

MAKEFLAGS	+= --no-print-directory
RM			:= rm -rf

all			: $(NAME)

$(DEPFILES)	:
include $(wildcard $(DEPFILES))

$(DEPDIR)/%.d	: ; @mkdir -p $(dir $@)

$(OBJS_DIR)/%.o	: $(SRCS_DIR)/%.c $(DEPDIR)/%.d | $(DEPDIR)/%.d
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) $(INC) -c $< -o $@

$(BINFILE)	: $(OBJS)
	$(CC) $(CFLAGS) $(INC) -o $(BINFILE) $(OBJS) $(LFLAGS)

$(HEXFILE)	: $(BINFILE)
	avr-objcopy --output-target ihex $(BINFILE) $(HEXFILE)


$(NAME)		: hex
			@$(MAKE) flash

hex			: $(HEXFILE)

flash		: $(HEXFILE)
			avrdude -c arduino -p m328p -b $(BAUDRATE) -P $(PORT) \
				-U flash:w:$(HEXFILE)

clean		:
			$(RM) $(BUILD_DIR)

re			:
	@$(MAKE) clean
	@$(MAKE) all $(filter-out re,$(MAKECMDGOALS))

nWerror		:
			@echo "WARN: Compiling without Werror flag!"
sanitize	:
			@echo "WARN: Compiling with fsanitize flag!"
g3			:
			@echo "WARN: Compiling with g3 flag!"
debug		:
			@echo "WARN: debug is enabled"
release		:
			@echo "WARN: Compiling with optimisation flag!"

.PHONY: \
 all clean re hex flash\
 nWerror sanitize g3 debug release
