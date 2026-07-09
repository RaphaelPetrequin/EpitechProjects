FROM whanos-python:latest
WORKDIR /app

COPY app/ ./app/

COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt && rm requirements.txt

RUN find . -type d -name "__pycache__" -exec rm -rf {} + || true

CMD ["python", "-m", "app"]
