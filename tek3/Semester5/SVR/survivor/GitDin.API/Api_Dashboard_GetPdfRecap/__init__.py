import json
import logging

from azure.functions import HttpRequest, HttpResponse
from AzureDatabaseClass.AzureDatabase import AzureDatabaseClass
from Auth_Jwt_Class.AuthJwt import AuthJwt

import matplotlib
matplotlib.use('Agg')
from matplotlib import pyplot as plt
import pandas as pd
from fpdf import FPDF
from datetime import datetime
from io import BytesIO

import json
import logging

def create_chart_data(views):
    plt.figure(figsize=(10, 5))
    plt.plot(views["Date"], views["Counter"], marker='o')
    plt.title('Website Views Of last 30 Days')
    plt.gca().invert_xaxis()
    plt.xlabel('Date')
    plt.xticks(rotation=290)
    plt.ylabel('Views')
    plt.grid(True)
    plt.tight_layout()
    chart_file = "/tmp/views_chart.png"
    plt.savefig(chart_file)
    plt.close()

def create_pdf(views, total_users, total_startups, total_views, name):
    pdf = FPDF()
    pdf.add_page()

    # Title and metrics
    pdf.set_font("Arial", 'B', 16)
    pdf.cell(0, 10, 'Dashboard Recap', ln=True, align='C')
    pdf.set_font("Arial", '', 12)
    pdf.cell(0, 10, f'Recap generated for: {name}', ln=True, align='C')
    pdf.ln(10)
    pdf.cell(0, 10, f'Total Users: {total_users}', ln=True)
    pdf.cell(0, 10, f'Total Startups: {total_startups}', ln=True)
    pdf.cell(0, 10, f'Total Views: {total_views}', ln=True)
    pdf.ln(10)

    # Chart
    chart_file = "/tmp/views_chart.png"
    create_chart_data(views)

    # Calculate remaining height
    y_pos = pdf.get_y() + 5
    pdf.image(chart_file, x=10, y=y_pos, w=pdf.w - 20, h=120)

    # Footer
    pdf.set_y(260)
    pdf.set_font('Arial', 'I', 8)
    footer_text = f"All rights reserved for Gitdin | Generated on {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}"
    pdf.cell(0, 10, footer_text, 0, 0, 'C')

    # Output PDF
    pdf_bytes = pdf.output(dest='S').encode('latin1')
    pdf_stream = BytesIO(pdf_bytes)
    pdf_stream.seek(0)
    return pdf_stream


def main(req: HttpRequest) -> HttpResponse:
    auth = AuthJwt()
    if not auth.is_token_valid(req, "admin"):
        return HttpResponse("Invalid token", status_code=401)
    name = auth.get_name(req)
    db = AzureDatabaseClass()
    db.connect()
    pdf_data = db.get_dashboard_data_for_pdf()
    db.close()
    views = {"Date": [], "Counter": []}
    for view in pdf_data.get('last_month_views', []):
        views["Date"].append(view.get("date"))
        views["Counter"].append(view.get("views"))

    total_users = pdf_data.get('total_users', 0)
    total_startups = pdf_data.get('total_startups', 0)
    total_views = pdf_data.get('total_views', 0)

    pdf_stream = create_pdf(views, total_users, total_startups, total_views, name)
    return HttpResponse(pdf_stream, mimetype='application/pdf',
                        headers={"Content-Disposition": f"attachment; filename=dashboard_recap_{datetime.now().date()}.pdf"})


def main(req: HttpRequest) -> HttpResponse:
    auth = AuthJwt()
    if not auth.is_token_valid(req, "admin"):
        return HttpResponse("Invalid token", status_code=401)
    name = auth.get_name(req)
    db = AzureDatabaseClass()
    db.connect()
    pdf_data = db.get_dashboard_data_for_pdf()
    db.close()
    views = {"Date": [], "Counter": []}
    for view in pdf_data.get('last_month_views', []):
        views["Date"].append(view.get("date"))
        views["Counter"].append(view.get("views"))

    total_users = pdf_data.get('total_users', 0)
    total_startups = pdf_data.get('total_startups', 0)
    total_views = pdf_data.get('total_views', 0)

    pdf_stream = create_pdf(views, total_users, total_startups, total_views, name)
    pdf_bytes = pdf_stream.getvalue()
    return HttpResponse(pdf_bytes, mimetype='application/pdf',
                        headers={"Content-Disposition": f"attachment; filename=dashboard_recap_{datetime.now().date()}.pdf"})
