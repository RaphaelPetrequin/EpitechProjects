FROM whanos-befunge:latest

WORKDIR /app
COPY app/*.bf .

RUN find . -mindepth 1 -not -name '*.bf' -exec rm -rf {} +

CMD ["bef", "main.bf"]
