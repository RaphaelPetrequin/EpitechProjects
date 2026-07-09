docker build -t glados-local:latest . 

if [ $? -ne 0 ]; then
    echo "Docker build failed"
    exit 1
fi

source .env

docker login -u kaiwinta --password-stdin <<< "$DOCKER_HUB_TOKEN"

docker tag glados-local:latest kaiwinta/glados:latest
docker push --quiet kaiwinta/glados:latest