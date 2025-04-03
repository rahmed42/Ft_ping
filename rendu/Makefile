# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/01/04 16:10:29 by rahmed            #+#    #+#              #
#    Updated: 2025/03/29 16:48:59 by rahmed           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME			=	ft_ping
MAKEFLAGS 		+= 	--no-print-directory

###########################################
## WATCH ICMP DETAILS :
# sudo tcpdump -vvv -n icmp

###########################################
# Default arguments for the tests :
BONUS_ENABLE	=	1

###########################################
# Default arguments for the tests :
ARG 			= 	-?
# ARG 			= 	--usage
# ARG 			= 	--help
# ARG 			= 	--version
# ARG 			= 	-V

# Bonus done :
# -c, --count=N
# -i, --interval=NUMBER
# -s, --size=NUMBER
# -T, --tos
# --ttl=N
# -W, --linger=N
# -w, --timeout=N
# -q/--quiet

## TESTS :
# ARG 			= 	-v 1.1.1.1
# ARG 			= 	-v www.google.fr
# ARG 			= 	-v
# ARG 			= 	--verbose
# ARG 			= 	-c2 -v 8.8.8.8 8.8.4.4
# ARG 			= 	-c2 --verbose 8.8.8.8

# ARG 			= 	-c1 10.0.2.0
# ARG 			= 	-c1 1.1.1.1
# ARG 			= 	-c1 -v 192.168.10.1
# ARG 			= 	-vc1 192.168.10.1

## TESTS BONUS :
# ARG 			= 	--quiet -c5 8.8.8.8
# ARG 			= 	-q -c2 8.8.8.8
# ARG 			= 	-qc2 8.8.8.8

# ARG 			= 	-w 5 8.8.8.8
# ARG 			= 	-w5 8.8.8.8
# ARG 			= 	--timeout=5 8.8.8.8

# ARG 			= 	-W 5 -c1 192.168.10.1
# ARG 			= 	-W5 -c1 192.168.10.1
# ARG 			= 	--linger=5 -c1 192.168.10.1

# ARG 			= 	--ttl=10 -c1 8.8.8.8

# ARG 			= 	-T4 -c2 8.8.8.8
# ARG 			= 	-T 5 -c 2 8.8.8.8
# ARG 			= 	--tos=6 -c2 8.8.8.8

# ARG 			= 	-s100 -c2 8.8.8.8
# ARG 			= 	-s 10 -c 2 8.8.8.8
# ARG 			= 	--size=0 -c2 8.8.8.8

# ARG 			= 	-i3 -c2 8.8.8.8
# ARG 			= 	-i 3 -c 2 8.8.8.8
# ARG 			= 	-i 0 -c 2 8.8.8.8 ## Invalid value too small
# ARG 			= 	--interval=3 -c2 8.8.8.8
# ARG 			= 	--interval=0 -c2 8.8.8.8 ## Invalid value too small

# ARG 			= 	-c2 -v www.8gjhghjfghj.fr
# ARG 			= 	-c2 -v www.google.fr
# ARG 			= 	-c02 1
# ARG 			= 	-c02 1.1.1.1
# ARG 			= 	-c01 8.8.8.8 8.8.4.4
# ARG 			= 	-c
# ARG 			= 	-c 1.1.1.1
# ARG 			= 	-c1.1.1.1
# ARG 			= 	-c 123zxx1.1.1.1
# ARG 			= 	-c -v 8.8.8.8
# ARG 			= 	-v -c 8.8.8.8
# ARG 			= 	-c1
# ARG 			= 	-c1 3 4 5
# ARG 			= 	-c 1 2 3 4
# ARG 			= 	-c1 1.1.1.1 8.8.8.8 4.4.4.4


# ARG 			= 	-c01 -v 42
# ARG 			= 	-c01 -v 1.1.1.1
# ARG 			= 	-v -c2 8.8.8.8
# ARG 			= 	--verbose -c2 8.8.8.8
# ARG 			= 	-c1 -v 1.1.1.1
# ARG 			= 	-c02 -v 8.8.8.8 8.8.4.4
# ARG 			= 	-c2v 1.1.1.1 ## error invalid value
# ARG 			= 	-vc001 8.8.8.8 8.8.4.4 ## error invalid value
# ARG 			= 	-c001v 8.8.8.8 8.8.4.4 ## error invalid value
# ARG 			= 	-c0002 8.8.8.8 8.8.4.4 ## error invalid value
# ARG 			= 	-c0002 -v 8.8.8.8 8.8.4.4 ## error invalid value
# ARG 			= 	-v -c1 --ttl=10 --tos=6 -s100 2 ## Force wrong frame to test Unreacheable details

###########################################
# Directories
SRC_DIR			=	src
INC_DIR			=	include
OBJ_PATH		=	obj/

###########################################
# Compilation
CC				=	gcc
RM				=	rm -f
AR				=	ar rcs
CFLAGS			=	-Wall -Wextra -Werror
FSFLAGS			=	-fsanitize=address

###########################################
# Bonus Enable
ifeq (${BONUS_ENABLE}, 1)
	BONUSFLAG	=	-DBONUS
endif

###########################################
# Sources and objects
SRCS			=	$(wildcard ${SRC_DIR}/*.c)
OSRCS			=	$(addprefix ${OBJ_PATH}, ${SRCS:${SRC_DIR}/%.c=%.o})

# Include directory
INCLUDES		=	-I./${INC_DIR} \
					-I./${SRC_DIR}

LDFLAGS			=	-L.

# Lib Math
LIBS			= 	-lm

###########################################
## Compilation rules
all: 			${NAME}

${NAME}: 		${OSRCS}
				@echo -n "${TXT_CYAN}\nBuilding ... ${FANCY_RESET}"
				@${CC} ${CFLAGS} ${FSFLAGS} ${OSRCS} -o ${NAME} ${LDFLAGS} ${LIBS}
				@echo "${TXT_GREEN}✅ Build complete: ${TXT_YELLOW}${NAME}${FANCY_RESET}"
				@echo -n "${TXT_CYAN}Adding capabilities ... "
				@sudo setcap cap_net_raw+ep ./${NAME}
				@echo "${TXT_GREEN}✅ Capabilities added to ${NAME}${FANCY_RESET}"

${OBJ_PATH}:
				@mkdir -p ${OBJ_PATH}
				@make check_ping_version

${OBJ_PATH}%.o: ${SRC_DIR}/%.c | ${OBJ_PATH}
				@echo "${TXT_BLUE}"
				@printf "🛠️ Compiling [$<] to [$@]"
				@${CC} -c ${CFLAGS} ${BONUSFLAG} -o $@ $< ${INCLUDES}
				@echo -n "${FANCY_RESET}"

clean :
				@echo "${TXT_YELLOW}~~~~~~~~~~ CLEAN ~~~~~~~~~~~~${TXT_RED}"
				@if [ -n "$(wildcard ${OBJ_PATH}*.o)" ]; then \
					${RM} ${OBJ_PATH}*.o; \
					echo "${TXT_MAGENTA}Removed object files${TXT_RED}"; \
				else \
					echo "${TXT_CYAN}No object files to remove${TXT_RED}"; \
				fi
				@if [ -d "${OBJ_PATH}" ]; then \
					${RM} -r "${OBJ_PATH}"; \
					echo "${TXT_MAGENTA}Removed folder${FANCY_RESET}"; \
				else \
					echo "${TXT_CYAN}No folder to remove${FANCY_RESET}"; \
				fi

fclean : 		clean
				@echo "${TXT_YELLOW}~~~~~~~~~~ FCLEAN ~~~~~~~~~~${TXT_RED}"
				@if [ -f "${NAME}" ]; then \
					${RM} ${NAME}; \
					echo "${TXT_MAGENTA}Removed binary file${FANCY_RESET}"; \
				else \
					echo "${TXT_CYAN}No binary to remove${FANCY_RESET}"; \
				fi

re			:	fclean all

## Have to be sudo
tools		:
				@echo "${TXT_YELLOW}~~~~~~~~~~ TOOLS ~~~~~~~~~~${TXT_CYAN}"
				@echo "Installing inetutils...${FANCY_RESET}"
				wget http://ftp.gnu.org/gnu/inetutils/inetutils-2.0.tar.gz
				tar -xvzf inetutils-2.0.tar.gz
				cd inetutils-2.0 && \
				./configure --prefix=/usr        \
				            --localstatedir=/var \
				            --disable-logger     \
				            --disable-whois      \
				            --disable-rcp        \
				            --disable-rexec      \
				            --disable-rlogin     \
				            --disable-rsh        \
				            --disable-servers && \
				make && sudo make install
				rm -rf inetutils*
				@echo "${TXT_GREEN}✅ inetutils 2.0 installed${FANCY_RESET}"
				sudo apt install tcpdump -y
				@echo "${TXT_GREEN}✅ tcpdump installed${FANCY_RESET}"
				ping --version

check_ping_version:
				@echo -n "${TXT_CYAN}System ping version..."
				@ping --version | grep -q "ping (GNU inetutils) 2.0" && \
					printf "${TXT_GREEN} ✅ ping (GNU inetutils) 2.0\n${FANCY_RESET}" || { \
					printf "${TXT_RED} ❌ Incorrect version of ping.\n${FANCY_RESET}"; \
					printf "Install inetutils 2.0 if needed for the tests with : ${TXT_CYAN}make tools\n${FANCY_RESET}";}

.PHONY		:	all clean fclean re tools check_ping_version test flush

###########################################
## OS Flags detection
UNAME_S			:=	$(shell uname -s)

## Test
test		:	all
				@echo "${TXT_CYAN}ft_ping:\n${TXT_YELLOW}./${NAME} ${ARG}\n${FANCY_RESET}"
				@./${NAME} ${ARG} || true
				@echo "${TXT_YELLOW}~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"
				@echo "${TXT_GREEN}REAL ping:\n${TXT_YELLOW}ping ${ARG}\n${FANCY_RESET}"
				@ping ${ARG} || true

## Extra rules
flush		:	fclean
				@echo "${TXT_YELLOW}\n~~~~~~~ Extra-CLEANING  ~~~~~~~~${TXT_RED}"
				${RM} *.o ${OBJ_PATH}
				@echo "${FANCY_RESET}"

###########################################
# Set COLORS
###########################################
TXT_RED		=	\033[1;31m
TXT_GREEN	=	\033[1;32m
TXT_YELLOW	=	\033[1;33m
TXT_BLUE	=	\033[1;34m
TXT_MAGENTA	=	\033[1;35m
TXT_CYAN	=	\033[1;36m
BCK_RED		=	\033[0;41m
BCK_GREEN	=	\033[0;42m
BCK_YELLOW	=	\033[0;43m
BCK_BLUE	=	\033[0;44m
BCK_MAGENTA	=	\033[0;45m
BCK_CYAN	=	\033[0;46m
FANCY_RESET	=	\033[0m
###########################################
