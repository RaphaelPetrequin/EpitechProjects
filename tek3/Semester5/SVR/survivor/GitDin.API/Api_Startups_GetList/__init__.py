import json
import logging

from azure.functions import HttpRequest, HttpResponse

from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass

def return_startup_amount():
    db = AzureDatabaseClass()
    db.connect()
    startup_amount = db.get_startup_amount()
    db.close()
    return HttpResponse(
        body=json.dumps({"startup_amount": startup_amount}),
        status_code=200,
        mimetype="application/json"
    )

def return_startup_by_id(startup_id: int):
    db = AzureDatabaseClass()
    db.connect()
    startup = db.get_startup_by_id(startup_id)
    db.close()
    if not startup:
        return HttpResponse(
            "Startup not found",
            status_code=404
        )
    return HttpResponse(
        body=json.dumps(startup),
        status_code=200,
        mimetype="application/json"
    )

def main(req: HttpRequest) -> HttpResponse:
    startup_status = req.route_params.get('startup_status')
    if startup_status == "amount":
        return return_startup_amount()
    if startup_status.isnumeric():
        return return_startup_by_id(int(startup_status))
    if startup_status not in ['all', 'seed', 'early', 'growth', 'scale']:
        return HttpResponse(
            "Invalid startup_status parameter. It must be one of: all, seed, early, growth, scale.",
            status_code=400
        )
    db = AzureDatabaseClass()
    db.connect()
    startups = db.get_startup_by_status(startup_status)
    db.close()
    return HttpResponse(
        body=json.dumps(startups),
        status_code=200,
        mimetype="application/json"
    )
