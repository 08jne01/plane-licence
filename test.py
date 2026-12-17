import requests

url = "http://localhost:8080/licence"

obj = {"hello" : "world"}

response = requests.post(url, "hello")

print(response.content)