// C++服务器端代码
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include "rapidjson/include/rapidjson/document.h"
#include "rapidjson/include/rapidjson/stringbuffer.h"
#include "rapidjson/include/rapidjson/writer.h"

using namespace rapidjson;
using namespace std;

#include <ctime>
#include <sys/time.h>
#include "PMiner.h"

//数据集名称 => 顶点数量
map<string, int> mp = {{"Wiki-Vote", 8298}, {"network", 7}};
string message = "Result from C++ library";

void wrap(double costTime, unsigned long long int finalCount, vector<vector<R_ID>> &res){
    
    //将结果封装成json格式
    Document document;
    Document::AllocatorType& allocator = document.GetAllocator();
    document.SetObject();

    Value object(kObjectType);
    object.AddMember("costTime", Value(costTime).Move(), allocator);
    object.AddMember("finalCount", Value(static_cast<uint64_t>(finalCount)).Move(), allocator);
    
    // 创建二维数组的 JSON 值
    Value resArray(kArrayType);

    for (const auto& row : res) {
        Value rowArray(kArrayType);
        for (const auto& element : row) {
            // 将元素添加到行数组中
            rowArray.PushBack(Value(element).Move(), allocator);
        }
        // 将行数组添加到二维数组中
        resArray.PushBack(rowArray, allocator);
    }

    object.AddMember("res", resArray, allocator);

    // 将对象作为根对象的成员添加到 document 中
    document.AddMember("data", object, allocator);

    // 将 JSON 转换为字符串
    StringBuffer buffer;
    rapidjson::Writer<StringBuffer> writer(buffer);
    document.Accept(writer);

    // 打印生成的 JSON 字符串
    message = buffer.GetString();
}

void pminer(string dataset, int thread_num, int vertice_num){
    
    std::string R_input_file = "./data/" + dataset + ".txt";
    std::string P_input_file = "./pattern/pat.txt";
    unsigned int R_vnums = mp[dataset];
    unsigned int P_vnums = vertice_num;
    int ThreadNum = thread_num;
    std::string Output_dir = "";
    // std::string Output_dir = argv[6];//sky211116
    // string startsIdsfile = argv[7]; //用于内存消耗测试，读入起始点地址
    //std::string flag=argv[6];//模式图的最小匹配节点是否有等价（对称）点，若有flag为true，否则flag为false
    cout<<"==============================================================================="<<endl;


	PMiner* pm = new PMiner();
    // pm->startsIdsfilename = startsIdsfile; //用于内存消耗测试，读入起始点地址
    pm->build_degree_R(R_input_file, R_vnums);
	pm->build_R_adj(R_input_file);
	pm->build_P_adj(P_input_file, P_vnums);
	pm->init(Output_dir, ThreadNum);//sky211116
    pm->matchPR_expand();
    pm->findSym();
    pm->build_constraint();
    pm->build_center_order();

    cout<<R_input_file<<endl;
    cout<<P_input_file<<endl;
    // cout<<"DEBUG: isequal: "<<pm->isEqCircle<<endl;

    struct timeval start_time, end_time, tmp_start, tmp_end;
    gettimeofday(&start_time, NULL);
    if(pm->isEqCircle){
        pm->searchALLCircle();
    }else{
        pm->searchAllPR();
    }
    gettimeofday(&tmp_end, NULL);
    double costTime = ((tmp_end.tv_sec - start_time.tv_sec) * 1000000 + (tmp_end.tv_usec - start_time.tv_usec)) / 1000000.0;
	std::cout << "graph mining time elapse:" << costTime << " s" << std::endl;
    
    //打印res结果集
    // cout<<"res.size: "<<pm->res.size()<<endl;
    // for (int i = 0; i < pm->res.size(); i++)
    // {
    //     cout<<"res[i]: "<<pm->res[i].size()<<endl;
    //     for (int j = 0; j < pm->res[i].size(); j++)
    //     {
    //         cout << pm->res[i][j] << " ";
    //     }
    //     cout<<endl;
    // }
    int num = 10;   //前端显示的结果数量
    vector<vector<unsigned>> newRes;
    if(pm->res.size() > num){
        random_shuffle(pm->res.begin(), pm->res.begin() + pm->resNum); // 首先打乱 res 中子数组的顺序
        newRes.assign(pm->res.begin(), pm->res.begin() + num); // 然后取前 num 个子数组
    }else{
        newRes = pm->res;
    }
    //封装成json
    wrap(costTime, pm->finalCount, newRes);
    delete pm;
}

void processRequest(const string& jsonParams)
{
    string dataset;
    int thread_num, block_size, vertice_num;

    // 解析JSON参数
    Document doc;
    doc.Parse(jsonParams.c_str());

    if (doc.HasParseError()) {
        cout << "Failed to parse JSON parameters." << endl;
        return;
    }

    if (doc.HasMember("dataset")) {
        dataset = doc["dataset"].GetString();
    }

    if (doc.HasMember("thread_num")) {
        thread_num = doc["thread_num"].GetInt();
    }

    if (doc.HasMember("block_size")) {
        block_size = doc["block_size"].GetInt();
    }

    if (doc.HasMember("vertice_num")) {
        vertice_num = doc["vertice_num"].GetInt();
    }

    ofstream out("./pattern/pat.txt");

    if (doc.HasMember("pattern")) {
        const Value& pattern = doc["pattern"];
        if (pattern.IsArray()) {
            for (SizeType i = 0; i < pattern.Size(); i++) {
                const Value& subArray = pattern[i];
                if (subArray.IsArray()) {
                    // 处理子数组
                    for (SizeType j = 0; j < subArray.Size(); j++) {
                        if (subArray[j].IsInt()) {
                            int value = subArray[j].GetInt();
                            // 处理子数组中的整数值
                            out<<value;
                            if(j != subArray.Size()-1)  out<<" ";
                        }
                    }
                    out<<endl;
                }
            }
        }
    }
    out.close();
    pminer(dataset, thread_num, vertice_num);
}



int main()
{
    int serverSocket, newSocket;
    struct sockaddr_in serverAddr;
    struct sockaddr_storage serverStorage;
    socklen_t addrSize;

    // 创建Socket
    serverSocket = socket(PF_INET, SOCK_STREAM, 0);

    // 绑定地址和端口
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(3456);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    memset(serverAddr.sin_zero, '\0', sizeof(serverAddr.sin_zero));
    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    // 监听连接
    if (listen(serverSocket, 10) == 0)
        cout << "Listening..." << endl;
    else
        cout << "Error in listening" << endl;

    addrSize = sizeof(serverStorage);
    while (true) {
        // 接受客户端连接
        newSocket = accept(serverSocket, (struct sockaddr*)&serverStorage, &addrSize);

        // 接收来自客户端的JSON参数
        char buffer[1024];
        int bytesRead = read(newSocket, buffer, sizeof(buffer));
        string jsonParams(buffer, bytesRead);
        cout<<"jsonParams: "<<jsonParams<<endl;
        processRequest(jsonParams);  // 处理请求，解析JSON参数

        cout<<"message: " << message << endl;
        send(newSocket, message.c_str(), message.length(), 0);  // 发送结果给客户端
    

        close(newSocket);
    }
    return 0;
}

/*
cd PMiner
make
./server
*/