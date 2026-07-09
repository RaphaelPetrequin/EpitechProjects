##
## EPITECH PROJECT, 2025
## GitDin.SyncApiData
## File description:
## sync
##

import requests
import logging
import json
import os
from dotenv import load_dotenv
from datetime import datetime

if os.path.exists('secrets.env'):
    load_dotenv('secrets.env')

logging.basicConfig(filename='pipeline_log.log', level=logging.INFO)

jeb_api_url = "https://api.jeb-incubator.com/"
azure_api_url = "https://gitdinapi-gzgweedxcghxbva3.francecentral-01.azurewebsites.net/api"

JEB_API_TOKEN = os.getenv("JEB_API_TOKEN")
AZURE_API_TOKEN = os.getenv("AZURE_API_TOKEN")

jeb_headers = {"X-Group-Authorization": JEB_API_TOKEN, "Accept": "application/json"} if JEB_API_TOKEN else {}

def get_jeb_data(endpoint : str) -> dict:
    endpoint = jeb_api_url + endpoint
    try:
        response = requests.get(url=endpoint, headers=jeb_headers, timeout=10)
        response.raise_for_status()
        return response.json()
    except requests.RequestException as e:
        logging.error(f"Error fetching data from {endpoint}: {e}")
        return {}

def sync_users():
    data = get_jeb_data("users")
    with open("users_logs.log", "w") as f:
        f.write(datetime.now().isoformat())
        f.write("\n")
        json.dump(data, f, indent=4)
    if data:
        try:
            response = requests.post(f"{azure_api_url}/users/bulk", json=data)
            response.raise_for_status()
            logging.info(f"Successfully synced users to Azure: {response.json()}")
        except requests.RequestException as e:
            logging.error(f"Error syncing users to Azure: {e}")

def sync_startups():
    data = get_jeb_data("startups")
    full_data = []
    if data:
        for item in data:
            full_data.append(get_jeb_data(f"startups/{item['id']}"))
        with open("startups_logs.log", "w") as f:
            f.write(datetime.now().isoformat())
            f.write("\n")
            json.dump(full_data, f, indent=4)
        try:
            response = requests.post(f"{azure_api_url}/startups/bulk", json=full_data)
            response.raise_for_status()
            logging.info(f"Successfully synced startups to Azure: {response.json()}")
        except requests.RequestException as e:
            logging.error(f"Error syncing startups to Azure: {e}")

def sync_investors():
    data = get_jeb_data("investors")
    with open("investors_logs.log", "w") as f:
        f.write(datetime.now().isoformat())
        f.write("\n")
        json.dump(data, f, indent=4)
    if data:
        try:
            response = requests.post(f"{azure_api_url}/investors/bulk", json=data)
            response.raise_for_status()
            logging.info(f"Successfully synced investors to Azure: {response.json()}")
        except requests.RequestException as e:
            logging.error(f"Error syncing investors to Azure: {e}")

def sync_partners():
    data = get_jeb_data("partners")
    with open("partners_logs.log", "w") as f:
        f.write(datetime.now().isoformat())
        f.write("\n")
        json.dump(data, f, indent=4)
    if data:
        try:
            response = requests.post(f"{azure_api_url}/partners/bulk", json=data)
            response.raise_for_status()
            logging.info(f"Successfully synced partners to Azure: {response.json()}")
        except requests.RequestException as e:
            logging.error(f"Error syncing partners to Azure: {e}")

def sync_news():
    data = get_jeb_data("news")
    full_data = []
    if data:
        for new_item in data:
            detailed_news = get_jeb_data(f"news/{new_item['id']}")
            full_data.append(detailed_news)
        with open("news_logs.log", "w") as f:
            f.write(datetime.now().isoformat())
            f.write("\n")
            json.dump(full_data, f, indent=4)
        try:
            response = requests.post(f"{azure_api_url}/news/bulk", json=full_data)
            response.raise_for_status()
            logging.info(f"Successfully synced news to Azure: {response.json()}")
        except requests.RequestException as e:
            logging.error(f"Error syncing news to Azure: {e}")

def sync_events():
    data = get_jeb_data("events")
    with open("events_logs.log", "w") as f:
        f.write(datetime.now().isoformat())
        f.write("\n")
        json.dump(data, f, indent=4)
    if data:
        try:
            response = requests.post(f"{azure_api_url}/events/bulk", json=data)
            response.raise_for_status()
            logging.info(f"Successfully synced events to Azure: {response.json()}")
        except requests.RequestException as e:
            logging.error(f"Error syncing events to Azure: {e}")

def main():
    sync_users()
    sync_startups()
    sync_investors()
    sync_partners()
    sync_news()
    sync_events()


if __name__ == "__main__":
    main()
