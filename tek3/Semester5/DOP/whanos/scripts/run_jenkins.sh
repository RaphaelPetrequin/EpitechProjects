#!/bin/bash

# Rebuild and restart Jenkins
docker-compose down
docker-compose build
docker-compose up -d
