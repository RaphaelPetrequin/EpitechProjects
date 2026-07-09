import json
import os
import requests

from azure.functions import HttpRequest, HttpResponse

def main(req: HttpRequest) -> HttpResponse:
    JEB_API_TOKEN = os.getenv("JEB_API_TOKEN")
    event_id = req.route_params.get('id')
    if not event_id or not event_id.isdigit():
        return HttpResponse(
            json.dumps({"error": "Event ID is required"}),
            status_code=400,
            mimetype="application/json"
        )
    event_id = int(event_id)
    jeb_headers = {"X-Group-Authorization": JEB_API_TOKEN, "Accept": "application/json"} if JEB_API_TOKEN else {}
    res = requests.get(f"https://api.jeb-incubator.com/events/{event_id}/image", headers=jeb_headers)
    if res.status_code != 200:
        return HttpResponse(
            json.dumps({"error": "Failed to fetch event image"}),
            status_code=res.status_code,
            mimetype="application/json"
        )
    return HttpResponse(
        res.content,
        mimetype="image/jpeg"
    )