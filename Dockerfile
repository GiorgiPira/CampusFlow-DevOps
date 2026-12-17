#use GCC to compile the C program
FROM gcc:14-bookworm AS builder

WORKDIR /app

#copy the C file
COPY campusflow.c .

#check the code for errors
RUN gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -O2 campusflow.c -o campusflow -lm

#running the unit tests
RUN ./campusflow --test

#create a smaller runtime image
FROM debian:bookworm-slim

WORKDIR /app

COPY --from=builder /app/campusflow /app/campusflow

#run the application as a non-root user
RUN groupadd --system campusflow && \
    useradd --system --gid campusflow --no-create-home campusflow

USER campusflow

ENTRYPOINT ["/app/campusflow"]

#default parameters
CMD ["80", "10", "200", "300", "5", "10"]