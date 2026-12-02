/*
 * @author: YuZhangWang
 * @date: 2022-06-18 15:42:23
 * @link: https://yuzhang.wang/
 */

#include <iostream>
#include <string>
#include <cstring>

using namespace std;

typedef struct EdgeNode  // 边表结点
{
    int Script;             // 顶点对应的下标
    int Weight;             // 权值
    struct EdgeNode* Next;  // 指向下一个邻接点
} EdgeNode;

typedef struct TopNode  // 顶点表结点
{
    char Data[50];        // 顶点数据
    EdgeNode* Edgefirst;  // 边表头指针
} TopNode, Box[100];

typedef struct  // 集合
{
    Box Box;
    int Topnum, Edgenum;  // 顶点数和边数
} MapBox;

class Map
{
    char Mapname[100][100] = {"行政楼",   "实验楼D", "教学楼A",      "篮球场",   "足球场",   "A4",       "实验楼C",
                              "教学楼B",  "A2",      "A6",           "计算机系", "苏果超市", "果曼优品", "实验楼A",
                              "教学楼C",  "图书馆",  "一食堂",       "D2",       "D8",       "C4",       "中国联通",
                              "羽毛球场", "网球场",  "B5",           "B7",       "D4",       "D6",       "C8",
                              "C6",       "三食堂",  "一鸣真鲜奶吧", "B11"};  // 储存地点信息

    int Distance[100][100] = {0};       // 存放两点之间的权值
    int Shortdistance[100][100] = {0};  // 存放最短路径两点之间距离
    int Shortpath[100][100] = {0};      // 储存最短路径信息
public:
    void InMap(MapBox* Map);                // 初始化地图
    void CreateMap(MapBox* Map);            // 创建地图
    void ShortWay(MapBox* Map);             // 利用Floryd算法计算各个顶点之间最短路径
    void ShowShortWay(int Begin, int End);  // 输出路径长度和具体路径
    void Add(MapBox* Map);                  // 添加一个景点
};

void Map::InMap(MapBox* Map)  // 初始化地图基本数据
{
    Map->Topnum = 32;  // 输入顶点数和边数
    Map->Edgenum = 59;
    Distance[0][2] = 60;

    Distance[1][2] = 190;
    Distance[1][7] = 210;
    Distance[1][6] = 70;

    Distance[2][7] = 80;
    Distance[2][16] = 320;
    Distance[2][3] = 120;

    Distance[3][7] = 100;
    Distance[3][14] = 170;
    Distance[3][4] = 80;

    Distance[4][11] = 180;
    Distance[4][8] = 90;
    Distance[4][5] = 140;

    Distance[5][9] = 70;

    Distance[6][7] = 220;
    Distance[6][10] = 50;

    Distance[7][10] = 210;
    Distance[7][14] = 90;
    Distance[7][16] = 260;

    Distance[8][11] = 110;
    Distance[8][9] = 60;

    Distance[9][11] = 110;

    Distance[10][17] = 190;
    Distance[10][13] = 50;

    Distance[11][16] = 80;
    Distance[11][12] = 90;

    Distance[12][16] = 100;

    Distance[13][17] = 160;
    Distance[13][18] = 170;
    Distance[13][15] = 120;
    Distance[13][14] = 190;

    Distance[14][15] = 80;
    Distance[14][16] = 210;

    Distance[15][18] = 140;
    Distance[15][20] = 200;
    Distance[15][21] = 170;

    Distance[16][21] = 200;
    Distance[16][23] = 80;

    Distance[17][25] = 60;
    Distance[17][18] = 70;

    Distance[18][26] = 70;
    Distance[18][19] = 120;

    Distance[19][20] = 60;

    Distance[20][21] = 100;
    Distance[20][22] = 110;
    Distance[20][27] = 130;
    Distance[20][28] = 120;

    Distance[21][22] = 90;

    Distance[22][29] = 120;
    Distance[22][30] = 110;
    Distance[22][24] = 110;

    Distance[23][24] = 80;

    Distance[24][30] = 40;

    Distance[25][26] = 80;

    Distance[26][27] = 80;

    Distance[28][29] = 80;

    Distance[29][31] = 180;
    Distance[29][30] = 100;

    Distance[30][31] = 100;
}

void Map::CreateMap(MapBox* Map)  // 创建地图
{
    EdgeNode* E;

    for (int I = 0; I < Map->Topnum; I++)  // 读入顶点信息，建立顶点表
    {
        strcpy(Map->Box[I].Data, Mapname[I]);  // 读入顶点信息
        Map->Box[I].Edgefirst = NULL;          // 将边表置为空表
    }

    for (int I = 0; I < Map->Topnum; I++)  // 建立边表（头插法）
    {
        for (int J = 0; J < I; J++)
        {
            int Temp;
            if (Distance[I][J] != 0 || Distance[J][I] != 0)
            {
                if (Distance[I][J] != 0)
                {
                    Temp = Distance[I][J];
                    Distance[J][I] = Distance[I][J];
                }
                else
                {
                    Temp = Distance[J][I];
                    Distance[I][J] = Distance[J][I];
                }

                E = new EdgeNode;
                E->Script = J;
                E->Next = Map->Box[I].Edgefirst;
                E->Weight = Temp;
                Map->Box[I].Edgefirst = E;

                E = new EdgeNode;

                E->Script = I;
                E->Next = Map->Box[J].Edgefirst;
                E->Weight = Temp;
                Map->Box[J].Edgefirst = E;
            }
        }
    }
}

void Map::ShortWay(MapBox* Map)
{
    for (int I = 0; I < Map->Topnum; ++I)
    {
        for (int J = 0; J < Map->Topnum; ++J)
        {
            if (Distance[I][J] == 0 && I != J)
            {
                Distance[I][J] = 10000;
            }
            Shortdistance[I][J] = Distance[I][J];
            Shortpath[I][J] = J;
        }
    }

    for (int K = 0; K < Map->Topnum; ++K)
    {
        for (int I = 0; I < Map->Topnum; ++I)
        {
            for (int J = 0; J < Map->Topnum; ++J)
            {
                if (Shortdistance[I][J] > Shortdistance[I][K] + Shortdistance[K][J])
                {
                    Shortdistance[I][J] = Shortdistance[I][K] + Shortdistance[K][J];
                    Shortpath[I][J] = Shortpath[I][K];
                }
            }
        }
    }
}

void Map::ShowShortWay(int Begin, int End)
{
    int Temp;
    cout << "起点:" << Mapname[Begin] << endl << "终点:" << Mapname[End] << endl;
    cout << "最短距离:" << Shortdistance[Begin][End] << endl;
    Temp = Shortpath[Begin][End];
    cout << "具体路径:" << Mapname[Begin] << "—>";

    while (Temp != End)
    {
        cout << Mapname[Temp] << "—>";
        Temp = Shortpath[Temp][End];
    }
    cout << Mapname[End] << endl << endl;
}

void Map::Add(MapBox* Map)
{
    int A, B;
    cout << "请输入需要添加的景点:";
    cin >> Mapname[Map->Topnum];
    Map->Topnum = Map->Topnum + 1;
    while (1)
    {
        char C;
        cout << "请输入与该景点相邻的景点下标以及两景点之间的距离:";
        cin >> A >> B;
        Distance[Map->Topnum - 1][A] = B;
        Map->Edgenum = Map->Edgenum + 1;
        cout << "是否继续添加? 输入y或n判断:";
        cin >> C;
        if (C == 'N' || C == 'n')
        {
            return;
        }
    }
}

int main()
{
    Map Guide;
    int Begin, End;
    MapBox* Map = new MapBox;
    Guide.InMap(Map);
    Guide.CreateMap(Map);
    Guide.ShortWay(Map);
    // guide.ShowMap(map);

    cout << "------------------------------------" << endl;
    cout << "--      欢迎使用校园导航系统      --" << endl;
    cout << "------------------------------------" << endl;
    int A;
    while (1)
    {
        cout << "  " << "--------------------------------" << endl;
        cout << "  " << "|  1.显示地图                  |" << endl;
        cout << "  " << "|  2.添加一个景点              |" << endl;
        cout << "  " << "|  3.查询两景点之间的最短路径  |" << endl;
        cout << "  " << "--------------------------------" << endl;
        cin >> A;
        switch (A)
        {
        case 1:
            system("mspaint SchoolMap.png");
            break;
        case 2:
            Guide.Add(Map);
            Guide.CreateMap(Map);
            Guide.ShortWay(Map);
            break;
        default:
            cout << "请输入起点和终点:";
            cin >> Begin >> End;
            Guide.ShowShortWay(Begin, End);
            break;
        }
    }
    return 0;
}