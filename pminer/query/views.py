from django.shortcuts import render
from django.core.paginator import Paginator
from django.http import HttpResponse, JsonResponse
import json
import socket
import pandas as pd
import numpy as np

from django.views.decorators.csrf import csrf_exempt
# Create your views here.

pattern_params = {}
pagelist = []
def index(request):
    return render(request, "index.html")

def chat(request):
    return render(request, "chat.html")

def config(request):
    return render(request, "visual.html")

def communicate_with_server(server_ip, server_port, message):
    # Create a socket object
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
        # Connect to the server
        s.connect((server_ip, server_port))

        # Send a message to the server
        s.sendall(message.encode())

        # Receive data from the server
        data = s.recv(1024)

    print('Received from server:', data.decode())
    return data.decode(), []


def nlpAnalysis(model, msg):
    pattern_params.clear()
    #########由交互app传递数据######
    pattern_params['vertice_num'] = 4
    #读取/Users/apple/demo/pminer/graph/3_p.txt文件
    file = './graph/4_p.txt'
    with open(file, 'r') as file:
    # 读取文件的每一行并将其分割为一个列表
        lines = file.readlines()
    # 使用列表推导式将每个字符串转换为一个整数列表
    array_2d = [[int(num) for num in line.split()] for line in lines]
    pattern_params['pattern'] = array_2d

    file = './graph/4_p_label.txt'
    with open(file, 'r') as file:
    # 读取文件的每一行并将其分割为一个列表
        lines = file.readlines()
    # 使用列表推导式将每个字符串转换为一个整数列表
    dict_data = {int(line.split()[0]): line.split()[1] for line in lines}
    pattern_params['pattern_label'] = dict_data
    ##############################

'''
def nlpAnalysis(model, msg):
    pattern_params.clear()
    # Server IP and port
    server_ip = '66.187.4.10'
    server_port = 10086
    res, tag = communicate_with_server(server_ip, server_port, msg)
    try:
        pattern_params['pattern'] = eval(res)
        pattern_params['pattern_label'] = eval(tag)
        pattern_params['vertice_num'] = max(num for sublist in pattern_params['pattern'] for num in sublist) + 1
    except:
        pattern_params['pattern'] = []
        pattern_params['pattern_label'] = []
        pattern_params['vertice_num'] = -1
'''

def sendMessage(request):
    msg = ''
    model = ''
    if request.method == 'POST':
        msg = request.POST.get('message')
        model = request.POST.get('model')
    print('model: {}, msg: {}'.format(model, msg))
    nlpAnalysis(model, msg)
    return JsonResponse(json.dumps({'pattern_params':pattern_params}), safe=False)


@csrf_exempt
def getResult(request):
    params = {}
    if request.method == 'POST':
        dataset = request.POST.get('dataset')
        thread_num = request.POST.get('thread_num')
        block_size = request.POST.get('block_size')
        
        params['dataset'] = dataset
        params['thread_num'] = int(thread_num)
        params['block_size'] = int(block_size)

    if(bool(params)):
        params.update(pattern_params)
        print(params)

        response_data = remote(params)
        response_data = json.loads(response_data)
        response_data['vertice_num'] = params['vertice_num']
        response_data['pattern'] = params['pattern']
        response_data['pattern_label'] = params['pattern_label']
        
        pagelist.clear()
        pagelist.append(response_data['data']['res'])
        return JsonResponse(json.dumps(response_data), safe=False)
    return render(request, "visual.html",  {"error": "参数错误"})


def remote(params):
    # 连接远程C++服务器
    server_address = '222.20.94.68'
    server_port = 53456

    try:
        client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        client_socket.connect((server_address, server_port))
        client_socket.settimeout(10.0)  # 设置超时时间为5秒
    except socket.error as e:
        print(f"Socket error when connect: {e}")
        return json.dumps({"error": str(e)})

    try:
        json_data = json.dumps(params)
        client_socket.sendall(json_data.encode())
    except socket.timeout:
        print("Timeout when sending data")
        return json.dumps({"error": "Timeout when sending data"})
    except socket.error as e:
        print(f"Socket error when sending data: {e}")
        return json.dumps({"error": str(e)})

    # 接收处理结果
    response_data = client_socket.recv(1024).decode()

    # 处理结果
    print(response_data)
    # 关闭连接
    client_socket.close()

    return response_data


def speech(request):
    return render(request, "temp1.html")