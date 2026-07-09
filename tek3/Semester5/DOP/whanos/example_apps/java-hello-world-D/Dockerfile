FROM whanos-java:latest

WORKDIR /app
COPY app/ ./app/

WORKDIR /app/app
RUN mvn package -DskipTests

RUN mvn package -DskipTests && \
    cp target/*.jar /app/app.jar && \
    rm -rf /app/src /app/target /app/pom.xml

CMD ["java", "-jar", "/app/app.jar"]
