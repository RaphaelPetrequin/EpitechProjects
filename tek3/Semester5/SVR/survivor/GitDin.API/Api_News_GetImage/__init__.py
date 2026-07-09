import json
import os
import requests

from azure.functions import HttpRequest, HttpResponse

def main(req: HttpRequest) -> HttpResponse:
    JEB_API_TOKEN = os.getenv("JEB_API_TOKEN")
    news_id = req.route_params.get('id')
    if not news_id or not news_id.isdigit():
        return HttpResponse(
            json.dumps({"error": "News ID is required"}),
            status_code=400,
            mimetype="application/json"
        )
    news_id = int(news_id)
    jeb_headers = {"X-Group-Authorization": JEB_API_TOKEN, "Accept": "application/json"} if JEB_API_TOKEN else {}
    res = requests.get(f"https://api.jeb-incubator.com/news/{news_id}/image", headers=jeb_headers)
    if res.status_code != 200:
        return HttpResponse(
            json.dumps({"error": "Failed to fetch news image"}),
            status_code=res.status_code,
            mimetype="application/json"
        )
    return HttpResponse(
        res.content,
        mimetype="image/jpeg"
    )