#use GCC to check the C program
FROM gcc:14-bookworm AS builder

WORKDIR /app

#copy the C file
COPY campusflow.c .

#check the code for errors
RUN gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -fsyntax-only campusflow.c