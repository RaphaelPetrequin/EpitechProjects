import json
import logging

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    try:
        body = req.get_json()
        logging.info(f"Request body: {body}")
        if not isinstance(body, list):
            raise ValueError("Expected a list of news")
    except Exception as e:
        logging.error(f"Invalid request body: {e}")
        return HttpResponse(
            body=json.dumps({"error": f"Invalid request body: {e}"}),
            status_code=400,
            mimetype="application/json"
        )

    results = []
    for news in body:
        try:
            news_date = news.get('news_date', None)
            location = news.get('location', None)
            title = news['title']
            category = news.get('category', None)
            news_id = news.get('startup_id', None)
            id = news['id']
            description = news["description"]
            results.append({
                "id": id,
                "news_date": news_date,
                "location": location,
                "title": title,
                "category": category,
                "startup_id": news_id,
                "description": description
            })
        except KeyError as e:
            logging.error(f"Missing key in news: {e}")
            results.append({
                "error": f"Missing key: {e}",
                "news": news
            })
    db = AzureDatabaseClass()
    db.connect()
    for news in results:
        if "error" not in news:
            db.upsert_news(news)
    db.close()
    return HttpResponse(
        body=json.dumps(results),
        status_code=201,
        mimetype="application/json"
    )