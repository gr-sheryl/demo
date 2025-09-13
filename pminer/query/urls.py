from django.urls import path

from . import views

app_name = "query"
urlpatterns = [
    path("", views.index, name="index"),
    path("config/", views.config, name="config"),
    path("getResult/", views.getResult, name="getResult"),
    path("chat/", views.chat, name="chat"),
    path("sendMessage/", views.sendMessage, name="sendMessage"),
    path("speech/", views.speech, name="speech"),
]