import json
import logging

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def main(req: HttpRequest) -> HttpResponse:
    try:
        body = req.get_json()
        logging.info(f"Request body: {body}")
        if not isinstance(body, list):
            raise ValueError("Expected a list of events")
    except Exception as e:
        logging.error(f"Invalid request body: {e}")
        return HttpResponse(
            body=json.dumps({"error": f"Invalid request body: {e}"}),
            status_code=400,
            mimetype="application/json"
        )

    results = []
    for events in body:
        try:
            name = events['name']
            dates = events['dates']
            location = events['location']
            description = events['description']
            event_type = events['event_type']
            target_audience = events['target_audience']
            id = events['id']
            results.append({
                "id": id,
                "name": name,
                "dates": dates,
                "location": location,
                "description": description,
                "event_type": event_type,
                "target_audience": target_audience
            })
        except KeyError as e:
            logging.error(f"Missing key in news: {e}")
            results.append({
                "error": f"Missing key: {e}",
                "events": events
            })
    db = AzureDatabaseClass()
    db.connect()
    for events in results:
        if "error" not in events:
            db.upsert_events(events)
    db.close()
    return HttpResponse(
        body=json.dumps(results),
        status_code=201,
        mimetype="application/json"
    )