docker build -t r-type-local:latest . 
if [ $? -ne 0 ]; then
    echo "Docker build failed"
    exit 1
fi
docker tag r-type-local:latest kaiwinta/r-type:latest
docker push --quiet kaiwinta/r-type:latest