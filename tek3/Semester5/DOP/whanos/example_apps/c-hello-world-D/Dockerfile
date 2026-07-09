FROM whanos-c:latest

WORKDIR /app
COPY . .

RUN make && \
    # Clean everything except the compiled binary
    find . -mindepth 1 -not -name 'test-app' -exec rm -rf {} +

CMD ["./test-app"]
