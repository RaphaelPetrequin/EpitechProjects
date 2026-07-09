FROM whanos-javascript:latest

WORKDIR /app

COPY package*.json ./

RUN npm install --omit=dev && npm cache clean --force

COPY app/ ./app/

# Clean temporary and cache files
RUN rm -rf /tmp/*

CMD ["node", "."]
