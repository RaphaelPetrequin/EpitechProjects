import azure.functions as func
import os
import mimetypes

# Get the full path to the swagger-ui folder
BASE_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "swagger-ui"))

def main(req: func.HttpRequest) -> func.HttpResponse:
    file_name = req.route_params.get('file')
    if not file_name:
        if req.url.endswith('/'):
            file_name = "index.html"
        else:
            return func.HttpResponse(
                status_code=302,
                headers={"Location": req.url + "/"}
            )

    file_path = os.path.join(BASE_DIR, file_name)

    if not os.path.exists(file_path):
        return func.HttpResponse(f"File not found: {file_path}", status_code=404)

    mime_type, _ = mimetypes.guess_type(file_path)
    with open(file_path, "rb") as f:
        return func.HttpResponse(f.read(), mimetype=mime_type)
