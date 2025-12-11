#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<easyx.h>
#include<time.h>
#include<io.h>
#include"systemcontrol.h"
#define DATA_FILE "misaka_data.dat"
#define MAX_MISAKA 100
typedef enum
{
    scene_menu,
    scene_query,
    scene_query_administrators,
    scene_query_sister,
    scene_query_sister_one,
    scene_edit,
    scene_edit_modify,
    scene_edit_modify_sister,
    scene_edit_add,
    scene_exit,
    scene_administrator_misaka,
    scene_administrator_misaka_misaka,
    scene_administrator_yifang
} scenestate;
scenestate currentscene=scene_menu;
//编辑修改控制
char modify_input_buffer[20] = "";  // 输入框内容
int modify_input_focus = 0;         // 输入框是否聚焦（0=未聚焦，1=聚焦）
int modify_error = 0;               // 错误提示（0=无错误，1=编号不存在）

//编辑修改sister所需变量
int modify_current_field = 0;  // 当前聚焦的字段 0=等级,1=部门,2=状态,3=健康度
int modify_temp_level = 1;      // 临时等级
int modify_temp_dept_index = 0; // 临时部门索引
char modify_temp_status[20];    // 临时状态
int modify_temp_health = 100;   // 临时健康度
int modify_dept_dropdown_open = 0; // 部门下拉框是否打开

// 编辑添加界面控制
char add_input_health[10] = "";          // 健康度输入
int add_temp_level = 1;                  // 临时等级
int add_temp_dept_index = 0;             // 临时部门索引
char add_temp_status[20] = "空闲";       // 临时状态，默认空闲
int add_dept_dropdown_open = 0;          // 部门下拉框是否打开
int add_current_field = 0;               // 当前聚焦的字段 0=等级,1=部门,2=状态,3=健康度
int add_health_focus = 0;                // 健康度输入框是否聚焦

//定义管理对象
struct people
{
    int number;//御坂编号10000+1...
    int level;//1-5
    char name[30];//御坂numder号
    char department[50];//所属部门
    char status[20];//离线//任务中//空闲
    int health;//1-100
};
struct superman
{
    int level;//1-5
    char name[30];//御坂numder号
    char department[50];//所属部门
    char status[20];//离线//任务中//空闲
};
//创建管理对象
people misaka[MAX_MISAKA];
superman misaka_mikoto, yifang,misaka_misaka;
//定义misaka计数
int misaka_count = 0;
int current_misaka_num = 0;
//定义按钮图片
IMAGE img_title,img_bk;
IMAGE img_button,img_button2;
IMAGE img_misaka, img_yifang, img_misaka_misaka,img_sister, img_misaka_introduction, img_misaka_misaka_introduction,img_yifang_introduction, img_misaka_sister_introduction;
//信息获取
ExMessage msg = { 0 };
int last_button_frame = -100;  // 初始值设为负数
const int FRAME_COOLDOWN = 10;  // 10帧冷却
// 部门列表
const char* departments[] = {
	"第7学区-常盘台中学",        // 大小姐学校
	"第3学区-能力开发局",         // 官方机构
	"第18学区-医疗研究中心",     // 医疗设施
	"第22学区-地下实验设施",     // 秘密基地
	"柊女子学院",               // 大小姐学校2
	"雾之丘女子学院",           // 能力者学校
	"长点上机学园",             // 精英学校
	"先进教育局",              // 管理机构
	"绝对能力进化实验设施"      // 御坂妹妹相关
};
//御坂首次初始化
void misaka_first_init(people* misaka,int n)//传入misaka数组和初始化数量
{
        // 1. 设置随机种子
        srand((unsigned int)time(NULL));
        // 2. 批量初始化
        for (int i = 0; i < n; i++)
        {
            // 2.1 设置编号（从10001开始）
            misaka[i].number = 10001 + i;
            // 2.2 设置名称
            sprintf_s(misaka[i].name, "御坂%05d号", misaka[i].number);
            // 2.3 随机分配能力等级（符合学园都市设定）
            // 概率分布：LV1-40%, LV2-30%, LV3-20%, LV4-9%, LV5-1%
            int rand_level = rand() % 100;
            if (rand_level < 40)
                misaka[i].level = 1;      // 低能力者
            else if (rand_level < 70)
                misaka[i].level = 2;      // 异能力者
            else if (rand_level < 90)
                misaka[i].level = 3;      // 强能力者
            else if (rand_level < 99)
                misaka[i].level = 4;      // 大能力者
            else
                misaka[i].level = 5;      // 超能力者（稀少）
            // 2.4 随机分配部门
            int dept_index = rand() % (sizeof(departments) / sizeof(departments[0]));
            strcpy_s(misaka[i].department, departments[dept_index]);

            // 2.5 设置状态（根据编号有一定规律）
            // 让前20%显示为"任务中"，中间60%"空闲"，后20%"离线"
            if (i < n * 0.2)
                strcpy_s(misaka[i].status, "任务中");
            else if (i < n * 0.8)
                strcpy_s(misaka[i].status, "空闲");
            else
                strcpy_s(misaka[i].status, "离线");

            // 2.6 设置健康度（根据不同等级有不同的基准值）
            int base_health;
            switch (misaka[i].level)
            {
            case 1: base_health = 70; break;  // 低能力者
            case 2: base_health = 80; break;  // 异能力者
            case 3: base_health = 85; break;  // 强能力者
            case 4: base_health = 90; break;  // 大能力者
            case 5: base_health = 95; break;  // 超能力者
            default: base_health = 75; break;
            }

            // 在基准值上下浮动±10点
            misaka[i].health = base_health + (rand() % 21) - 10;

            // 确保健康度在合理范围内（1-100）
            if (misaka[i].health < 1) misaka[i].health = 1;
            if (misaka[i].health > 100) misaka[i].health = 100;

            // 离线状态的御坂健康度较低
            if (strcmp(misaka[i].status, "离线") == 0)
            {
                misaka[i].health -= 20;
                if (misaka[i].health < 1) misaka[i].health = 1;
            }
        }
}
//贴图透明化
void TransparentImage(int  picture_x, int picture_y, IMAGE* picture) //x为载入图片的X坐标，y为Y坐标
{

    // 变量初始化
    DWORD* dst = GetImageBuffer();    // GetImageBuffer()函数，用于获取绘图设备的显存指针，EASYX自带
    DWORD* draw = GetImageBuffer();
    DWORD* src = GetImageBuffer(picture); //获取picture的显存指针
    int picture_width = picture->getwidth(); //获取picture的宽度，EASYX自带
    int picture_height = picture->getheight(); //获取picture的高度，EASYX自带
    int graphWidth = getwidth();       //获取绘图区的宽度，EASYX自带
    int graphHeight = getheight();     //获取绘图区的高度，EASYX自带
    int dstX = 0;    //在显存里像素的角标

    // 实现透明贴图 公式： Cp=αp*FP+(1-αp)*BP ， 贝叶斯定理来进行点颜色的概率计算
    for (int iy = 0; iy < picture_height; iy++)
    {
        for (int ix = 0; ix < picture_width; ix++)
        {
            int srcX = ix + iy * picture_width; //在显存里像素的角标
            int sa = ((src[srcX] & 0xff000000) >> 24); //0xAArrggbb;AA是透明度
            int sr = ((src[srcX] & 0xff0000) >> 16); //获取RGB里的R
            int sg = ((src[srcX] & 0xff00) >> 8);   //G
            int sb = src[srcX] & 0xff;              //B
            if (ix >= 0 && ix <= graphWidth && iy >= 0 && iy <= graphHeight && dstX <= graphWidth * graphHeight)
            {
                dstX = (ix + picture_x) + (iy + picture_y) * graphWidth; //在显存里像素的角标
                int dr = ((dst[dstX] & 0xff0000) >> 16);
                int dg = ((dst[dstX] & 0xff00) >> 8);
                int db = dst[dstX] & 0xff;
                draw[dstX] = ((sr * sa / 255 + dr * (255 - sa) / 255) << 16)  //公式： Cp=αp*FP+(1-αp)*BP  ； αp=sa/255 , FP=sr , BP=dr
                    | ((sg * sa / 255 + dg * (255 - sa) / 255) << 8)         //αp=sa/255 , FP=sg , BP=dg
                    | (sb * sa / 255 + db * (255 - sa) / 255);              //αp=sa/255 , FP=sb , BP=db
            }
        }
    }
}
//判断是否第一次运行
int is_fun_first()
{
    return (_access(DATA_FILE, 0) != 0);
}
//文件读取
int load_from_file(const char* filename)
{
    FILE* fp = fopen(filename, "rb");
    if (!fp) return 0;

    int count = 0;
    if (fread(&count, sizeof(int), 1, fp) != 1)
    {
        fclose(fp);
        return 0;
    }

    if (count > MAX_MISAKA) count = MAX_MISAKA;

    misaka_count = fread(misaka, sizeof(struct people), count, fp);

    fclose(fp);
    return misaka_count > 0;
}
// 文件保存
void save_to_file(struct people* misaka_array, int count)
{
    FILE* fp = fopen(DATA_FILE, "wb");
    if (!fp) return;

    fwrite(&count, sizeof(int), 1, fp);
    fwrite(misaka_array, sizeof(struct people), count, fp);

    fclose(fp);
}
//御坂初始化
void misaka_init()
{
    if (is_fun_first())
    {
        misaka_first_init(misaka,50);
        save_to_file(misaka,50);
    }
    else
    {
        load_from_file(DATA_FILE);
    }
}
//管理员初始化
void superman_init()
{
    //御坂美琴初始化
    misaka_mikoto.level=5;
    strcpy(misaka_mikoto.name,"御坂美琴—超电磁炮");
    strcpy(misaka_mikoto.department,"第7学区-常盘台中学");
    strcpy(misaka_mikoto.status,"空闲");
    //一方通行初始化
    yifang.level = 5;
    strcpy(yifang.name, "一方通行");
    strcpy(yifang.department, "第18学区-医疗研究中心");
    strcpy(yifang.status, "离线");
    //御坂御坂初始化
    misaka_misaka.level = 0;
    strcpy(misaka_misaka.name, "御坂御坂—最后之作");
    strcpy(misaka_misaka.department, "第18学区-医疗研究中心");
    strcpy(misaka_misaka.status, "离线");
}

//初始化
void init()
{
	//初始化加载图片
	loadimage(&img_bk, "./picture/bk.png");
	loadimage(&img_title,"./picture/title.png");
    loadimage(&img_misaka, "./picture/misaka.png");
    loadimage(&img_yifang,  "./picture/yifang.png");
    loadimage(&img_misaka_misaka, "./picture/misaka_misaka.png");
    loadimage(&img_sister, "./picture/sister.png");
    loadimage(&img_button, "./picture/button.png");
    loadimage(&img_button2, "./picture/button2.png");
    loadimage(&img_misaka_introduction, "./picture/misaka_introduction.png");
    loadimage(&img_misaka_misaka_introduction, "./picture/misaka_misaka_introduction.png");
    loadimage(&img_yifang_introduction, "./picture/yifang_introduction.png");
    loadimage(&img_misaka_sister_introduction, "./picture/misaka_sister_introduction.png");
    //初始化成员
    misaka_init();
    superman_init();
}
//按钮点击判定
bool button(int x,int y,int w,int h)
{
    static int frame_count = 0;
    frame_count++;

    // 检查帧冷却
    if (frame_count - last_button_frame < FRAME_COOLDOWN)
        return false;
    if (msg.message == WM_LBUTTONUP && isArea(msg.x, msg.y, x, y, w, h))
    {
        last_button_frame = frame_count;
        return 1;
    }
    return 0;
}
//绘制按钮
void draw_button(int x, int y, int w, int h, const char* text)
{
    //按钮图样
    TransparentImage(x, y, &img_button);
    //字
    settextstyle(40,0,"宋体");
    settextcolor(BROWN);
    setbkmode(TRANSPARENT);
    int hspace = (w - textwidth(text)) / 2;
    int vspace = (h - textheight(text)) / 2;
    outtextxy(x + hspace, y + vspace, text);
}
void draw_button2(int x, int y, int w, int h, const char* text)
{
    //按钮图样
    TransparentImage(x, y, &img_button2);
    //字
    settextstyle(20,0,"宋体");
    settextcolor(BLACK);
    setbkmode(TRANSPARENT);
    int hspace = (w - textwidth(text)) / 2;
    int vspace = (h - textheight(text)) / 2;
    outtextxy(x + hspace, y + vspace, text);
}
//管理员基本信息展示
void draw_administrator_show(int x, int y, superman person)
{
    // 信息框尺寸
    int width = 300;
    int height = 400;
    // 1. 绘制背景框
    setfillcolor(RGB(240, 248, 255));  // 淡蓝色背景
    setlinecolor(RGB(70, 130, 180));   // 钢蓝色边框
    setlinestyle(PS_SOLID, 3);
    solidrectangle(x, y, x + width, y + height);
    rectangle(x, y, x + width, y + height);
    // 2. 绘制标题栏
    setfillcolor(RGB(70, 130, 180));
    solidrectangle(x, y, x + width, y + 50);
    // 标题文字 - 使用普通字符串
    settextcolor(WHITE);
    setbkmode(TRANSPARENT);
    // 使用LOGFONT设置字体（多字节兼容）
    LOGFONT f;
    gettextstyle(&f);
    f.lfHeight = 20;
    f.lfWeight = FW_BOLD;
    strcpy(f.lfFaceName, "微软雅黑");
    settextstyle(&f);
    // 使用textwidth计算居中位置
    int titleWidth = textwidth("管理员信息");
    outtextxy(x + (width - titleWidth) / 2, y + 15, "管理员信息");
    // 3. 设置正文字体
    f.lfHeight = 14;
    f.lfWeight = FW_NORMAL;
    strcpy(f.lfFaceName, "宋体");
    settextstyle(&f);
    // 信息起始位置
    int infoY = y + 70;
    int lineHeight = 30;
    // 4. 绘制等级信息
    settextcolor(RGB(105, 105, 105));  // 暗灰色
    outtextxy(x + 30, infoY, "能力等级：");
    // 等级数值
    char levelStr[50];
    sprintf(levelStr, "LV.%d", person.level);
    // 根据等级设置颜色
    COLORREF levelColor;
    switch (person.level) {
    case 0: levelColor = RGB(128, 128, 128); break;  // 灰色
    case 1: levelColor = RGB(34, 139, 34); break;    // 绿色
    case 2: levelColor = RGB(30, 144, 255); break;   // 蓝色
    case 3: levelColor = RGB(186, 85, 211); break;   // 紫色
    case 4: levelColor = RGB(255, 140, 0); break;    // 橙色
    case 5: levelColor = RGB(220, 20, 60); break;    // 红色
    default: levelColor = BLACK; break;
    }
    settextcolor(levelColor);
    outtextxy(x + 110, infoY, levelStr);
    // 5. 绘制姓名信息
    infoY += lineHeight;
    settextcolor(RGB(105, 105, 105));
    outtextxy(x + 30, infoY, "姓    名：");
    settextcolor(BLACK);
    outtextxy(x + 110, infoY, person.name);
    // 6. 绘制部门信息
    infoY += lineHeight;
    settextcolor(RGB(105, 105, 105));
    outtextxy(x + 30, infoY, "所属部门：");
    settextcolor(RGB(0, 100, 0));  // 深绿色
    outtextxy(x + 110, infoY, person.department);
    // 7. 绘制状态信息
    infoY += lineHeight;
    settextcolor(RGB(105, 105, 105));
    outtextxy(x + 30, infoY, "当前状态：");
    // 根据状态设置颜色
    if (strcmp(person.status, "空闲") == 0)
        settextcolor(RGB(0, 128, 0));      // 绿色
    else if (strcmp(person.status, "任务中") == 0)
        settextcolor(RGB(255, 140, 0));    // 橙色
    else if (strcmp(person.status, "离线") == 0)
        settextcolor(RGB(128, 128, 128));  // 灰色
    else
        settextcolor(BLACK);
    outtextxy(x + 110, infoY, person.status);
    // 8. 绘制底部装饰线
    infoY += 40;
    setlinecolor(RGB(200, 200, 200));
    setlinestyle(PS_SOLID, 1);
    line(x + 20, infoY, x + width - 20, infoY) ;
    // 9. 绘制底部文字
    infoY += 20;
    settextcolor(RGB(160, 160, 160));
    outtextxy(x + (width - textwidth("学园都市管理系统")) / 2,
        infoY, "学园都市管理系统");
}
// 绘制管理员介绍信息框
void draw_administrator_introduction(int x, int y, const char* str)
{
    // 信息框尺寸
    int width = 800;
    int height = 300;
    // 1. 绘制背景框
    // 阴影
    setfillcolor(RGB(200, 200, 200));
    solidrectangle(x + 6, y + 6, x + width + 6, y + height + 6);
    // 主背景（浅米黄色，更护眼）
    setfillcolor(RGB(255, 250, 240));  // 花色，比古董白更亮
    solidrectangle(x, y, x + width, y + height);
    // 外边框（深棕色）
    setlinecolor(RGB(139, 69, 19));  // 鞍褐色
    setlinestyle(PS_SOLID, 4);
    rectangle(x + 2, y + 2, x + width - 2, y + height - 2);
    // 内边框（金色装饰线）
    setlinecolor(RGB(218, 165, 32));  // 金色
    setlinestyle(PS_SOLID, 2);
    rectangle(x + 8, y + 8, x + width - 8, y + height - 8);
    // 2. 标题栏（减小高度）
    setfillcolor(RGB(139, 69, 19, 150));  // 半透明鞍褐色
    solidrectangle(x + 15, y + 15, x + width - 15, y + 55);
    // 标题文字 - 提高清晰度
    settextcolor(RGB(255, 250, 240));  // 花色文字，与背景形成对比
    setbkmode(TRANSPARENT);
    // 设置标题字体 - 使用兼容性更好的设置
    LOGFONT titleFont;
    gettextstyle(&titleFont);
    titleFont.lfHeight = 24;
    titleFont.lfWeight = FW_BOLD;
    titleFont.lfQuality = PROOF_QUALITY;        // ★ 改为PROOF_QUALITY，兼容性好 ★
    titleFont.lfCharSet = DEFAULT_CHARSET;      // ★ 使用默认字符集 ★
    titleFont.lfOutPrecision = OUT_TT_PRECIS;   // ★ TrueType输出精度 ★
    strcpy(titleFont.lfFaceName, "微软雅黑");
    settextstyle(&titleFont);
    // 标题文字带装饰
    const char* title = "【人物档案】";
    int titleWidth = textwidth(title);
    outtextxy(x + (width - titleWidth) / 2, y + 28, title);
    // 3. 设置正文字体 - 提高清晰度
    LOGFONT textFont;
    gettextstyle(&textFont);
    textFont.lfHeight = 18;
    textFont.lfWeight = FW_NORMAL;
    textFont.lfQuality = PROOF_QUALITY;        // ★ 改为PROOF_QUALITY ★
    textFont.lfCharSet = DEFAULT_CHARSET;      // ★ 使用默认字符集 ★
    textFont.lfOutPrecision = OUT_TT_PRECIS;   // ★ TrueType输出精度 ★
    strcpy(textFont.lfFaceName, "微软雅黑");
    settextstyle(&textFont);
    // 4. 绘制介绍文字（自动换行，适配大字）
    int textX = x + 30;
    int textY = y + 70;
    int lineWidth = width - 60;
    int lineHeight = 28;
    // 当前行缓存
    char currentLine[256] = "";
    int currentLineWidth = 0;
    int lineCount = 0;
    const int MAX_LINES = 9;
    // ★ 方法1：使用纯黑色，最高对比度 ★
    settextcolor(RGB(0, 0, 0));  // 纯黑色
    // ★ 方法2：为文字添加轻微阴影（提高可读性）★
    LOGFONT shadowFont;
    gettextstyle(&shadowFont);
    shadowFont.lfHeight = 18;
    shadowFont.lfWeight = FW_NORMAL;
    shadowFont.lfQuality = PROOF_QUALITY;
    shadowFont.lfCharSet = DEFAULT_CHARSET;
    shadowFont.lfOutPrecision = OUT_TT_PRECIS;
    strcpy(shadowFont.lfFaceName, "微软雅黑");
    // 处理字符串，支持中文换行
    int i = 0;
    int tempTextY = textY;  // 临时Y坐标
    while (str[i] != '\0' && lineCount < MAX_LINES)
    {
        // 如果是中文字符
        if ((unsigned char)str[i] > 127 && str[i + 1] != '\0')
        {
            // 复制中文字符（2个字节）
            char chinese[3] = { str[i], str[i + 1], '\0' };

            // 检查添加这个中文字符后是否超出行宽
            int charWidth = textwidth(chinese);
            if (currentLineWidth + charWidth > lineWidth)
            {
                // ★ 先绘制文字阴影（略微偏移）★
                settextcolor(RGB(200, 200, 200));  // 浅灰色阴影
                settextstyle(&shadowFont);
                outtextxy(textX + 1, tempTextY + 1, currentLine);

                // ★ 再绘制主文字 ★
                settextcolor(RGB(0, 0, 0));  // 纯黑色
                settextstyle(&textFont);
                outtextxy(textX, tempTextY, currentLine);

                tempTextY += lineHeight;
                lineCount++;

                // 开始新行
                strcpy(currentLine, chinese);
                currentLineWidth = charWidth;
            }
            else
            {
                // 添加到当前行
                strcat(currentLine, chinese);
                currentLineWidth += charWidth;
            }
            i += 2;
        }
        else if (str[i] == '\n')  // 处理换行符
        {
            if (currentLine[0] != '\0')
            {
                // ★ 先绘制阴影 ★
                settextcolor(RGB(200, 200, 200));
                settextstyle(&shadowFont);
                outtextxy(textX + 1, tempTextY + 1, currentLine);
                // ★ 再绘制主文字 ★
                settextcolor(RGB(0, 0, 0));
                settextstyle(&textFont);
                outtextxy(textX, tempTextY, currentLine);
            }
            tempTextY += lineHeight;
            lineCount++;
            // 重置当前行
            strcpy(currentLine, "");
            currentLineWidth = 0;
            i++;
        }
        else if (str[i] == ' ' || str[i] == '　')  // 空格处理
        {
            // 检查空格后是否需要换行
            if (currentLineWidth + textwidth(" ") > lineWidth)
            {
                if (currentLine[0] != '\0')
                {
                    // ★ 先绘制阴影 ★
                    settextcolor(RGB(200, 200, 200));
                    settextstyle(&shadowFont);
                    outtextxy(textX + 1, tempTextY + 1, currentLine);

                    // ★ 再绘制主文字 ★
                    settextcolor(RGB(0, 0, 0));
                    settextstyle(&textFont);
                    outtextxy(textX, tempTextY, currentLine);
                }

                tempTextY += lineHeight;
                lineCount++;
                strcpy(currentLine, "");
                currentLineWidth = 0;
            }
            else
            {
                strcat(currentLine, " ");
                currentLineWidth += textwidth(" ");
            }
            i++;
        }
        else  // 英文字符或其他
        {
            char singleChar[2] = { str[i], '\0' };
            int charWidth = textwidth(singleChar);

            if (currentLineWidth + charWidth > lineWidth)
            {
                if (currentLine[0] != '\0')
                {
                    // ★ 先绘制阴影 ★
                    settextcolor(RGB(200, 200, 200));
                    settextstyle(&shadowFont);
                    outtextxy(textX + 1, tempTextY + 1, currentLine);

                    // ★ 再绘制主文字 ★
                    settextcolor(RGB(0, 0, 0));
                    settextstyle(&textFont);
                    outtextxy(textX, tempTextY, currentLine);
                }

                tempTextY += lineHeight;
                lineCount++;
                strcpy(currentLine, singleChar);
                currentLineWidth = charWidth;
            }
            else
            {
                strcat(currentLine, singleChar);
                currentLineWidth += charWidth;
            }
            i++;
        }

        // 如果达到最大行数，停止显示
        if (lineCount >= MAX_LINES)
        {
            if (currentLineWidth > 0)
            {
                // 截断并添加省略号
                int maxChars = strlen(currentLine);
                if (maxChars > 10)
                {
                    currentLine[maxChars - 3] = '.';
                    currentLine[maxChars - 2] = '.';
                    currentLine[maxChars - 1] = '.';
                    currentLine[maxChars] = '\0';
                }
            }
            break;
        }
    }
    // 输出最后一行
    if (currentLine[0] != '\0' && lineCount < MAX_LINES)
    {
        // ★ 先绘制阴影 ★
        settextcolor(RGB(200, 200, 200));
        settextstyle(&shadowFont);
        outtextxy(textX + 1, tempTextY + 1, currentLine);

        // ★ 再绘制主文字 ★
        settextcolor(RGB(0, 0, 0));
        settextstyle(&textFont);
        outtextxy(textX, tempTextY, currentLine);
    }
    // 5. 绘制底部装饰（调整位置）
    int bottomY = y + height - 35;
    setlinecolor(RGB(218, 165, 32));
    setlinestyle(PS_SOLID, 3);
    line(x + 30, bottomY, x + width - 30, bottomY);
    // 6. 绘制页码/提示
    LOGFONT smallFont;
    gettextstyle(&smallFont);
    smallFont.lfHeight = 16;
    smallFont.lfWeight = FW_NORMAL;
    smallFont.lfQuality = PROOF_QUALITY;      // ★ 使用PROOF_QUALITY ★
    smallFont.lfCharSet = DEFAULT_CHARSET;    // ★ 默认字符集 ★
    smallFont.lfOutPrecision = OUT_TT_PRECIS;
    strcpy(smallFont.lfFaceName, "楷体");
    settextstyle(&smallFont);
    settextcolor(RGB(139, 69, 19));
    const char* footer = "※ 学园都市官方档案 ※";
    int footerWidth = textwidth(footer);
    outtextxy(x + (width - footerWidth) / 2, y + height - 20, footer);
}

//绘制首页图像
void draw_menu()
{
    TransparentImage(135,20,&img_title);
    draw_button(290,285,321,160,"query");
    draw_button(290, 285+45+160, 321, 160, "edit");
    draw_button(290, 285+45+45+160+160, 321, 160, "exit");
}
//首页界面控制逻辑
void update_menu()
{
    if (button(290, 285, 321, 160))//query
    {
        currentscene = scene_query;
        return;
    }
    if (button(290, 285 + 45 + 160, 321, 160))//edit
    {
        currentscene = scene_edit;
        return;
    }
    if (button(290, 285 + 45 + 45 + 160 + 160, 321, 160))//exit
    {
        currentscene = scene_exit;
        return;
    }
}//


//绘制查询界面1
void draw_query()
{
    draw_button(290, 285, 321, 160, "administrators");
    draw_button(290, 285 + 45 + 160, 321, 160, "sisters");
    draw_button(290, 285 + 45 + 45 + 160 + 160, 321, 160, "return");
}
//查询界面1控制逻辑
void update_query()
{
    if (button(290, 285, 321, 160))//管理员查询
    {
        currentscene = scene_query_administrators;
        return;
    }
    if (button(290, 285 + 45 + 160, 321, 160))//御坂妹妹查询
    {
        currentscene = scene_query_sister;
        return;
    }
    if (button(290, 285 + 45 + 45 + 160 + 160, 321, 160))//return
    {
        currentscene = scene_menu;
        return;
    }
}


//管理员查询界面绘制
void draw_query_administrators()
{
    putimage(100, 50, &img_misaka);
    putimage(100+250, 50, &img_misaka_misaka);
    putimage(100+250+250, 50, &img_yifang);
    draw_button2(780, 830, 100, 50, "return");
}
//管理员查询界面功能
void update_query_administrators()
{
    if (button(780, 830, 100, 50))
    {
        currentscene = scene_query;
    }
    if (button(100, 50, 200, 200))
    {
        currentscene = scene_administrator_misaka;
    }
    if (button(100+250, 50, 200, 200))
    {
        currentscene = scene_administrator_misaka_misaka;
    }
    if (button(600, 50, 200, 200))
    {
        currentscene = scene_administrator_yifang;
    }
}


//绘制御坂美琴信息界面
void draw_administrator_misaka()
{
    char str[] = "御坂美琴，这位来自日本神奈川县的常盘台中学二年级学生，是学园都市七名顶尖超能力者中位列第三的“超电磁炮”。她不仅拥有161cm的挺拔身姿，更继承了父母御坂旅挂与御坂美铃的直爽性格与细腻内心，私下里还是个对“呱太”毫无抵抗力的可爱少女。她的强大与活力，是科学侧能力开发的璀璨成果。作为顶级的电击使，她能够自由驾驭十亿伏特的高压电流、电磁波与磁力。其招牌必杀技“超电磁炮”，能将一枚普通硬币加速到三倍音速射出，兼具惊人的破坏力与精准度。而在近战时，她能操控铁砂凝聚成锋利的“铁砂之剑”，或释放出迅如光箭的“雷击之枪”，攻防一体的战斗风格令人惊叹。她的人生曾因“绝对能力者进化计划”而蒙上阴影，但美琴以惊人的勇气与决心，亲手扭转了命运。她不仅奋起终结了那个残酷的实验，更成为了上万名“妹妹们”最温暖、最可靠的姐姐与守护者，用行动赢得了充满希望的未来。";
    draw_administrator_introduction(50,500,str);
    draw_administrator_show(500, 50, misaka_mikoto);
    putimage(50, 50, &img_misaka_introduction);
    draw_button2(20, 830, 100, 50, "return");
}
//御坂美琴界面功能
void update_administrator_misaka()
{
    if (button(20, 830, 100, 50))
    {
        currentscene = scene_query_administrators;
    }
}
//绘制御坂御坂界面
void draw_administrator_misaka_misaka()
{
    char str[] = "御坂御坂，代号“最后之作”，是御坂美琴克隆体“妹妹们”中最为特殊的一个。外表是约十岁的娇小少女，茶色短发和同样颜色的瞳孔，身穿常盘台中学的儿童款校服。她并非用于战斗，而是作为防止妹妹们失控的“安全装置”与“指挥塔”被制造出来，连接着整个御坂网络。她的能力与她的姐姐们同源，但应用方式截然不同。作为“司令塔”，她拥有通过网络对所有妹妹们进行意识连接、信息同步甚至下达基础指令的权限。尽管自身战斗能力远低于一般妹妹，但在关键时刻，她能成为统合所有克隆体力量与信息的核心节点，发挥出超越个体的战略价值。她的诞生源于一场悲剧的实验，但她的存在本身却成为了希望与联结的象征。被上条当麻从培养装置中救出后，她以孩童般纯真的视角重新认识世界，并像一块海绵般吸收着知识与情感。她称美琴为“姐姐大人”，发自内心地仰慕与依赖；她与一方通行形成了奇妙的“家人”羁绊，用无条件的信任与陪伴，成为了对方最重要的“心灵安定装置”。最后之作的故事，是一个关于新生、救赎与家庭之爱的温暖物语，证明了即使是最初被定义为“工具”的存在，也能拥抱最美好的人性光辉。";
    draw_administrator_introduction(50, 500, str);
    draw_administrator_show(500, 50, misaka_misaka);
    putimage(50, 50, &img_misaka_misaka_introduction);
    draw_button2(20, 830, 100, 50, "return");
}
//御坂御坂界面功能
void update_administrator_misaka_misaka()
{
    if (button(20, 830, 100, 50))
    {
        currentscene = scene_query_administrators;
    }
}
//绘制一方通行界面
void draw_administrator_yifang()
{
    char str[] = "一方通行，是学园都市七位超能力者中稳居第一位的绝对强者。 他标志性的苍白头发与赤红瞳孔，源自能力的副作用，也勾勒出其孤高而扭曲的初始形象。他的超能力“矢量操作”堪称概念级防御与攻击的顶点，能够自由操控一切能量方向，这使得任何物理攻击对他完全无效，甚至能将攻击力完美反弹。然而，这位立于科学侧顶点的怪物，内心却深陷于对“最强”意义的迷茫与空虚。为了追求“无敌”的证明，他自愿参与了惨绝人寰的“绝对能力者进化计划”，在实验中屠杀了近一万名御坂妹妹。这并非出于纯粹的邪恶，而是扭曲逻辑下对“成为绝对恶以隔绝世界”的绝望尝试。他人生的转折点，始于与最后之作的相遇。这个本该被他抹杀的最后之作，以孩童的纯真与无畏，像一道光刺破了他用暴力筑起的高墙。为了保护她，一方通行第一次理解了“守护”的意义，这份责任迫使他重新选择道路。从此，他放弃了追求无敌的虚妄，转而用这份足以毁灭世界的力量，去守护那唯一的光。他成为了暗夜的守护者，默默背负罪孽，用行动寻求救赎。一方通行的故事，是一个从“最强”走向“至善”的残酷而温柔的物语，证明了真正的强大，源于为所爱之人而战的意志。";
    draw_administrator_introduction(50, 500, str);
    draw_administrator_show(500, 50, yifang);
    putimage(50, 50, &img_yifang_introduction);
    draw_button2(20, 830, 100, 50, "return");
}
//一方通信界面功能
void update_administrator_yifang()
{
    if (button(20, 830, 100, 50))
    {
        currentscene = scene_query_administrators;
    }
}

// 绘制御坂妹妹信息框
void draw_sister(int x, int y, people mis)
{
    // 1. 绘制头像框（66.5宽 × 79高）
    int width = 67;  // 取整，66.5约等于67
    int imageHeight = 55;  // 图片高度
    int totalHeight = 79;  // 总高度
    // 头像框背景（浅灰色）
    setfillcolor(RGB(240, 240, 240));
    setlinecolor(RGB(180, 180, 180));
    setlinestyle(PS_SOLID, 1);
    solidrectangle(x, y, x + width, y + totalHeight);
    rectangle(x, y, x + width, y + totalHeight);
    // 内边框（装饰线）
    setlinecolor(RGB(220, 220, 220));
    rectangle(x + 2, y + 2, x + width - 2, y + totalHeight - 2);
    // 2. 绘制头像图片（55像素高）
    putimage(x, y, width, imageHeight, &img_sister, 0, 0);
    // 3. 绘制编号信息（在头像下方，y+55位置）
    settextcolor(RGB(50, 50, 50));  // 深灰色
    setbkmode(TRANSPARENT);
    settextstyle(10, 0, "黑体");  // 小字体显示编号
    char numberStr[20];
    sprintf(numberStr, "No.%05d", mis.number);
    // 计算文字居中位置
    int textWidth = textwidth(numberStr);
    int textX = x + (width - textWidth) / 2;
    outtextxy(textX, y + 55, numberStr);
    // 4. 绘制状态指示圆（在编号下方，y+55+14位置）
    int circleY = y + 55 + 14;  // y+69位置
    int circleX = x + width / 2;  // 水平居中
    int circleRadius = 4;  // 小圆点半径
    // 根据状态选择颜色
    COLORREF statusColor;
    if (strcmp(mis.status, "任务中") == 0) {
        statusColor = RGB(255, 0, 0);    // 红色
    }
    else if (strcmp(mis.status, "空闲") == 0) {
        statusColor = RGB(0, 200, 0);    // 绿色
    }
    else if (strcmp(mis.status, "离线") == 0) {
        statusColor = RGB(150, 150, 150); // 灰色
    }
    else {
        statusColor = RGB(200, 200, 0);  // 黄色（未知状态）
    }
    // 绘制状态圆点
    setfillcolor(statusColor);
    setlinecolor(statusColor);
    fillellipse(circleX - circleRadius, circleY - circleRadius,
        circleX + circleRadius, circleY + circleRadius);
    // 5. 可选：在状态圆点旁边添加状态文字（如果需要）
    settextstyle(10, 0, "黑体");  // 再加大一点，换黑体  
    char statusShort[10];
    // 根据状态显示缩写
    if (strcmp(mis.status, "任务中") == 0) {
        strcpy(statusShort, "任务");
    }
    else if (strcmp(mis.status, "空闲") == 0) {
        strcpy(statusShort, "空闲");
    }
    else if (strcmp(mis.status, "离线") == 0) {
        strcpy(statusShort, "离线");
    }
    else {
        strcpy(statusShort, "未知");
    }
    // 显示状态文字（在圆点右侧）
    int statusTextWidth = textwidth(statusShort);
    outtextxy(circleX + circleRadius + 2, circleY - 4, statusShort);
}

//御坂妹妹单独个体界面绘制
void draw_query_sister_one(people sister)
{
    draw_button2(20, 830, 100, 50, "return");
    // 名片位置和大小
    int cardX = 80;
    int cardY = 60;
    int cardWidth = 740;
    int cardHeight = 690;
    // 照片位置和大小（在名片内部）
    int photoX = 100;
    int photoY = 80;
    int photoWidth = 250;
    int photoHeight = 250;
    // 1. 绘制名片背景和边框
    setfillcolor(RGB(250, 250, 252));  // 浅灰色背景
    setlinecolor(RGB(200, 200, 210));  // 边框颜色
    setlinestyle(PS_SOLID, 2);
    solidrectangle(cardX, cardY, cardX + cardWidth, cardY + cardHeight);
    rectangle(cardX, cardY, cardX + cardWidth, cardY + cardHeight);

    // 2. 绘制照片区域（预留，画一个占位框）
    setfillcolor(RGB(240, 240, 245));  // 照片背景色
    setlinecolor(RGB(180, 180, 195));  // 照片边框色
    solidrectangle(photoX, photoY, photoX + photoWidth, photoY + photoHeight);
    rectangle(photoX, photoY, photoX + photoWidth, photoY + photoHeight);

    // 在照片区域中心显示"照片"文字
    settextcolor(RGB(150, 150, 165));
    setbkmode(TRANSPARENT);
    settextstyle(16, 0, "Microsoft YaHei");
    const char* photoText = "[御坂妹妹照片]";
    int photoTextWidth = textwidth(photoText);
    outtextxy(photoX + (photoWidth - photoTextWidth) / 2,
        photoY + photoHeight / 2 - 8, photoText);

    // 3. 绘制信息区域（在照片右侧）
    int infoX = photoX + photoWidth + 40;  // 照片右侧40像素
    int infoY = photoY;
    int infoWidth = cardWidth - (infoX - cardX) - 40;

    // 绘制标题"御坂妹妹详细信息"
    settextcolor(RGB(60, 60, 80));
    settextstyle(30, 0, "Microsoft YaHei");
    const char* title = "御坂妹妹详细信息";
    outtextxy(infoX, infoY, title);

    // 标题下划线
    setlinecolor(RGB(100, 100, 180));
    line(infoX, infoY + 35, infoX + textwidth(title), infoY + 35);

    // 4. 绘制详细信息（从标题下方开始）
    int detailY = infoY + 60;
    int lineHeight = 30;  // 行高

    // 设置详情文字样式
    settextstyle(25, 0, "宋体");

    // 编号信息
    settextcolor(RGB(80, 80, 100));
    char numberText[50];
    sprintf(numberText, "编号: %05d", sister.number);
    outtextxy(infoX, detailY, numberText);

    // 等级信息
    char levelText[50];
    sprintf(levelText, "等级: Lv.%d", sister.level);
    outtextxy(infoX, detailY + lineHeight, levelText);

    // 姓名信息
    char nameText[50];
    sprintf(nameText, "姓名: %s", sister.name);
    outtextxy(infoX, detailY + lineHeight * 2, nameText);

    // 部门信息
    char deptText[100];
    sprintf(deptText, "所属部门: %s", sister.department);
    outtextxy(infoX, detailY + lineHeight * 3, deptText);

    // 5. 绘制状态信息（特殊显示）
    int statusY = detailY + lineHeight * 4 + 10;

    // 状态标签背景
    setfillcolor(RGB(245, 245, 250));
    setlinecolor(RGB(220, 220, 230));
    solidrectangle(infoX, statusY, infoX + 120, statusY + 30);
    rectangle(infoX, statusY, infoX + 120, statusY + 30);

    // 状态文字
    settextstyle(25, 0, "Microsoft YaHei");
    outtextxy(infoX + 10, statusY + 6, "状态:");

    // 根据状态显示不同颜色
    COLORREF statusColor;
    if (strcmp(sister.status, "任务中") == 0) {
        statusColor = RGB(220, 50, 50);    // 红色
    }
    else if (strcmp(sister.status, "空闲") == 0) {
        statusColor = RGB(50, 180, 50);    // 绿色
    }
    else if (strcmp(sister.status, "离线") == 0) {
        statusColor = RGB(120, 120, 120);  // 灰色
    }
    else {
        statusColor = RGB(200, 160, 0);    // 黄色
    }

    // 状态值
    settextcolor(statusColor);
    settextstyle(25, 0, "Microsoft YaHei");
    outtextxy(infoX + 130, statusY + 4, sister.status);

    // 6. 绘制健康度进度条（在照片下方区域）
    int healthY = photoY + photoHeight + 40;
    int healthWidth = photoWidth;

    // 健康度标签
    settextcolor(RGB(80, 80, 100));
    settextstyle(25, 0, "Microsoft YaHei");
    char healthLabel[50];
    sprintf(healthLabel, "健康度: %d/100", sister.health);
    outtextxy(photoX, healthY, healthLabel);

    // 进度条背景
    int barY = healthY + 30;
    setfillcolor(RGB(230, 230, 235));
    setlinecolor(RGB(180, 180, 190));
    solidrectangle(photoX, barY, photoX + healthWidth, barY + 20);
    rectangle(photoX, barY, photoX + healthWidth, barY + 20);

    // 进度条前景（根据健康度显示不同颜色）
    int barWidth = (int)(healthWidth * sister.health / 100.0);
    if (sister.health >= 70) {
        setfillcolor(RGB(80, 180, 80));    // 绿色：健康
    }
    else if (sister.health >= 40) {
        setfillcolor(RGB(255, 180, 0));    // 黄色：一般
    }
    else {
        setfillcolor(RGB(220, 60, 60));    // 红色：不健康
    }
    solidrectangle(photoX, barY, photoX + barWidth, barY + 20);

    // 进度条边框
    setlinecolor(RGB(150, 150, 160));
    rectangle(photoX, barY, photoX + healthWidth, barY + 20);

    // 7. 绘制健康度百分比文字
    char percentText[10];
    sprintf(percentText, "%d%%", sister.health);
    settextcolor(RGB(40, 40, 50));
    setbkmode(OPAQUE);
    setbkcolor(RGB(230, 230, 235));  // 背景色匹配进度条
    int textCenterX = photoX + healthWidth / 2 - textwidth(percentText) / 2;
    outtextxy(textCenterX, barY + 2, percentText);
    setbkmode(TRANSPARENT);  // 恢复透明背景模式

    // 8. 绘制备注区域（在健康度下方）
    int remarkY = barY + 40;
    settextcolor(RGB(100, 100, 120));
    settextstyle(25, 0, "宋体");

    // 根据健康度显示不同的备注
    const char* remark;
    if (sister.health >= 90) {
        remark = "状态极佳，适合执行高难度任务";
    }
    else if (sister.health >= 70) {
        remark = "状态良好，可正常执行任务";
    }
    else if (sister.health >= 50) {
        remark = "状态一般，建议适当休息";
    }
    else if (sister.health >= 30) {
        remark = "状态较差，需要医疗观察";
    }
    else {
        remark = "状态危急，需要立即治疗";
    }

    outtextxy(photoX, remarkY, remark);

    // 9. 绘制底部装饰线
    setlinecolor(RGB(210, 210, 220));
    line(cardX + 40, cardY + cardHeight - 30,
        cardX + cardWidth - 40, cardY + cardHeight - 30);

    // 10. 绘制底部版权信息
    settextcolor(RGB(150, 150, 160));
    settextstyle(20, 0, "Microsoft YaHei");
    const char* footer = "学园都市 · 御坂妹妹网络系统";
    int footerWidth = textwidth(footer);
    outtextxy(cardX + (cardWidth - footerWidth) / 2,
        cardY + cardHeight - 20, footer);
    putimage(100, 80, &img_misaka_sister_introduction);
}
//御坂妹妹单独个体功能
void update_query_sister_one()
{
    if (button(20, 830, 100, 50))
    {
        currentscene = scene_query_sister;
    }
}

 //sister查询界面绘制
void draw_query_sister()
{
    int ct = 0;
    for (int i = 1; i <= 10; i++)
    {
        for (int j = 1; j <= 10; j++)
        {
            ct++;
            draw_sister(50+(j-1)*(66.5+15),10+(i-1)*(10+79), misaka[ct-1]);
            if (ct == misaka_count)break;
        }
        if (ct == misaka_count)break;
    }
    draw_button2(780, 830, 100, 50, "return");
}
// sister查询界面功能
void update_query_sister()
{
    int ct = 0;
    for (int i = 1; i <= 10; i++)
    {
        for (int j = 1; j <= 10; j++)
        {
            ct++;
            if (button(50 + (j - 1) * (66.5 + 15), 10 + (i - 1) * (10 + 79), 66.5, 79))
            {
                current_misaka_num = ct-1;
                currentscene = scene_query_sister_one;
            }
            if (ct == misaka_count)break;
        }
        if (ct == misaka_count)break;
    }
    if (button(780, 830, 100, 50))
    {
        currentscene = scene_query;
    }
}

//绘制编辑界面
void draw_edit()
{
    draw_button2(20, 830, 100, 50, "return");
    draw_button(79, 350, 321, 160, "modify");
    draw_button(500, 350, 321, 160, "add");
}
//编辑界面控制逻辑
void update_edit()
{
    if (button(79, 350, 321, 160))
    {
        currentscene = scene_edit_modify;
    }
    if (button(500, 350, 321, 160))
    {
        currentscene = scene_edit_add;
    }
    if (button(20, 830, 100, 50))
    {
        currentscene = scene_menu;
    }
}

//绘制修改sister界面
void draw_edit_modify_sister()
{
    // 获取当前要修改的御坂
    people* current_sister = &misaka[current_misaka_num];

    // 1. 绘制标题
    settextcolor(RGB(60, 60, 80));
    settextstyle(36, 0, "微软雅黑");
    setbkmode(TRANSPARENT);

    char title[100];
    sprintf(title, "修改御坂妹妹信息 (编号: %05d)", current_sister->number);
    int titleWidth = textwidth(title);
    outtextxy((900 - titleWidth) / 2, 60, title);

    // 2. 绘制基本信息区域
    int baseX = 150;
    int baseY = 150;
    int lineHeight = 50;

    settextstyle(24, 0, "宋体");

    // 编号（不可修改）
    settextcolor(RGB(100, 100, 120));
    outtextxy(baseX, baseY, "编    号:");
    settextcolor(RGB(50, 50, 50));
    char numberStr[20];
    sprintf(numberStr, "%05d", current_sister->number);
    outtextxy(baseX + 150, baseY, numberStr);

    // 姓名（不可修改）
    baseY += lineHeight;
    settextcolor(RGB(100, 100, 120));
    outtextxy(baseX, baseY, "姓    名:");
    settextcolor(RGB(50, 50, 50));
    outtextxy(baseX + 150, baseY, current_sister->name);

    // 3. 绘制等级修改区域
    baseY += lineHeight + 20;
    settextcolor(RGB(100, 100, 120));
    outtextxy(baseX, baseY, "能力等级:");

    // 等级选择按钮（1-5）
    int levelX = baseX + 150;
    int levelY = baseY - 10;  // 按钮稍微上移一点，和文字对齐
    int levelBtnWidth = 60;
    int levelBtnHeight = 40;

    for (int i = 1; i <= 5; i++) {
        int btnX = levelX + (i - 1) * (levelBtnWidth + 10);

        // 判断是否被选中
        if (modify_current_field == 0 && modify_temp_level == i) {
            setfillcolor(RGB(70, 130, 180));  // 选中状态
            setlinecolor(RGB(50, 100, 150));
        }
        else if (current_sister->level == i) {
            setfillcolor(RGB(100, 180, 230));  // 原始值
            setlinecolor(RGB(80, 150, 200));
        }
        else {
            setfillcolor(RGB(220, 220, 220));  // 未选中
            setlinecolor(RGB(180, 180, 180));
        }

        setlinestyle(PS_SOLID, 2);
        solidrectangle(btnX, levelY, btnX + levelBtnWidth, levelY + levelBtnHeight);
        rectangle(btnX, levelY, btnX + levelBtnWidth, levelY + levelBtnHeight);

        // 等级文字
        settextcolor(WHITE);
        settextstyle(20, 0, "微软雅黑");
        char levelStr[10];
        sprintf(levelStr, "LV.%d", i);
        int textW = textwidth(levelStr);
        outtextxy(btnX + (levelBtnWidth - textW) / 2, levelY + 8, levelStr);

        // 等级描述
        settextstyle(14, 0, "宋体");
        const char* levelDesc[] = { "", "低能力者", "异能力者", "强能力者", "大能力者", "超能力者" };
        settextcolor(RGB(100, 100, 120));
        if (i == modify_temp_level) {
            int descW = textwidth(levelDesc[i]);
            outtextxy(btnX + (levelBtnWidth - descW) / 2, levelY + levelBtnHeight + 5, levelDesc[i]);
        }
    }

    // 4. 绘制部门修改区域
    baseY = levelY + levelBtnHeight + 50;  // 留出更多空间给等级描述
    settextcolor(RGB(100, 100, 120));
    settextstyle(24, 0, "宋体");
    outtextxy(baseX, baseY, "所属部门:");

    // 部门选择框
    int deptX = baseX + 150;
    int deptY = baseY - 10;  // 和文字对齐
    int deptWidth = 400;
    int deptHeight = 40;

    // 部门框背景
    if (modify_current_field == 1) {
        setfillcolor(RGB(255, 255, 240));
        setlinecolor(RGB(70, 130, 180));
    }
    else {
        setfillcolor(RGB(250, 250, 250));
        setlinecolor(RGB(180, 180, 180));
    }
    solidrectangle(deptX, deptY, deptX + deptWidth, deptY + deptHeight);
    rectangle(deptX, deptY, deptX + deptWidth, deptY + deptHeight);

    // 部门文字
    settextcolor(RGB(50, 50, 50));
    settextstyle(20, 0, "宋体");
    outtextxy(deptX + 10, deptY + 8, departments[modify_temp_dept_index]);

    // 下拉箭头
    setfillcolor(RGB(150, 150, 150));
    solidrectangle(deptX + deptWidth - 35, deptY + 10,
        deptX + deptWidth - 10, deptY + deptHeight - 10);

    // 下拉列表（如果打开）
    if (modify_dept_dropdown_open) {
        setfillcolor(RGB(255, 255, 255));
        setlinecolor(RGB(200, 200, 200));
        int dropdownHeight = 9 * 30;  // 最多显示9个部门
        solidrectangle(deptX, deptY + deptHeight, deptX + deptWidth, deptY + deptHeight + dropdownHeight);
        rectangle(deptX, deptY + deptHeight, deptX + deptWidth, deptY + deptHeight + dropdownHeight);

        settextcolor(RGB(50, 50, 50));
        for (int i = 0; i < 9; i++) {
            int itemY = deptY + deptHeight + i * 30;

            // 鼠标悬停效果
            if (isArea(msg.x, msg.y, deptX, itemY, deptWidth, 30)) {
                setfillcolor(RGB(240, 240, 255));
                solidrectangle(deptX, itemY, deptX + deptWidth, itemY + 30);
            }

            // 当前选中项
            if (i == modify_temp_dept_index) {
                setfillcolor(RGB(230, 240, 255));
                solidrectangle(deptX, itemY, deptX + deptWidth, itemY + 30);
            }

            outtextxy(deptX + 10, itemY + 5, departments[i]);
        }
    }

    // 5. 绘制状态修改区域
    baseY = deptY + deptHeight + (modify_dept_dropdown_open ? 270 : 50);  // 根据下拉框是否打开调整
    settextcolor(RGB(100, 100, 120));
    settextstyle(24, 0, "宋体");
    outtextxy(baseX, baseY, "当前状态:");

    // 状态选择按钮
    int statusX = baseX + 150;
    int statusY = baseY - 10;  // 和文字对齐
    int statusBtnWidth = 120;
    int statusBtnHeight = 40;

    const char* statusOptions[] = { "任务中", "空闲", "离线" };
    COLORREF statusColors[] = { RGB(220, 50, 50), RGB(50, 180, 50), RGB(120, 120, 120) };

    for (int i = 0; i < 3; i++) {
        int btnX = statusX + i * (statusBtnWidth + 15);

        // 判断是否被选中
        if (modify_current_field == 2 && strcmp(modify_temp_status, statusOptions[i]) == 0) {
            setfillcolor(statusColors[i]);
            setlinecolor(RGB(50, 50, 50));
        }
        else if (strcmp(current_sister->status, statusOptions[i]) == 0) {
            setfillcolor(statusColors[i]);
            setlinecolor(RGB(180, 180, 180));
        }
        else {
            setfillcolor(RGB(220, 220, 220));
            setlinecolor(RGB(180, 180, 180));
        }

        solidrectangle(btnX, statusY, btnX + statusBtnWidth, statusY + statusBtnHeight);
        rectangle(btnX, statusY, btnX + statusBtnWidth, statusY + statusBtnHeight);

        // 状态文字
        settextcolor(WHITE);
        settextstyle(20, 0, "微软雅黑");
        int textW = textwidth(statusOptions[i]);
        outtextxy(btnX + (statusBtnWidth - textW) / 2, statusY + 8, statusOptions[i]);
    }

    // 6. 绘制健康度修改区域
    baseY = statusY + statusBtnHeight + 50;
    settextcolor(RGB(100, 100, 120));
    settextstyle(24, 0, "宋体");
    outtextxy(baseX, baseY, "健康度:");

    // 健康度数值显示
    char healthStr[20];
    sprintf(healthStr, "%d/100", modify_temp_health);
    settextcolor(RGB(50, 50, 50));
    outtextxy(baseX + 350, baseY, healthStr);

    // 健康度滑块背景
    int sliderX = baseX + 150;
    int sliderY = baseY - 10;  // 和文字对齐
    int sliderWidth = 300;
    int sliderHeight = 30;

    setfillcolor(RGB(230, 230, 230));
    setlinecolor(RGB(180, 180, 180));
    solidrectangle(sliderX, sliderY, sliderX + sliderWidth, sliderY + sliderHeight);
    rectangle(sliderX, sliderY, sliderX + sliderWidth, sliderY + sliderHeight);

    // 健康度滑块前景（根据健康度显示颜色）
    int sliderFillWidth = (int)(sliderWidth * modify_temp_health / 100.0);
    COLORREF healthColor;
    if (modify_temp_health >= 70) {
        healthColor = RGB(80, 180, 80);
    }
    else if (modify_temp_health >= 40) {
        healthColor = RGB(255, 180, 0);
    }
    else {
        healthColor = RGB(220, 60, 60);
    }
    setfillcolor(healthColor);
    solidrectangle(sliderX, sliderY, sliderX + sliderFillWidth, sliderY + sliderHeight);

    // 滑块拖拽点
    int sliderDotX = sliderX + sliderFillWidth - 8;
    int sliderDotY = sliderY - 5;
    setfillcolor(RGB(255, 255, 255));
    setlinecolor(RGB(50, 50, 50));
    fillellipse(sliderDotX, sliderDotY, sliderDotX + 16, sliderDotY + 16);

    // 7. 绘制操作按钮
    int buttonY = sliderY + sliderHeight + 50;

    // 保存按钮
    int saveX = 300;
    int saveWidth = 120;
    int saveHeight = 50;

    setfillcolor(RGB(70, 180, 70));
    setlinecolor(RGB(50, 140, 50));
    solidrectangle(saveX, buttonY, saveX + saveWidth, buttonY + saveHeight);
    rectangle(saveX, buttonY, saveX + saveWidth, buttonY + saveHeight);

    settextcolor(WHITE);
    settextstyle(24, 0, "微软雅黑");
    const char* saveText = "保存";
    int saveTextW = textwidth(saveText);
    outtextxy(saveX + (saveWidth - saveTextW) / 2, buttonY + 12, saveText);

    // 取消按钮
    int cancelX = 500;
    int cancelWidth = 120;

    setfillcolor(RGB(220, 100, 100));
    setlinecolor(RGB(180, 70, 70));
    solidrectangle(cancelX, buttonY, cancelX + cancelWidth, buttonY + saveHeight);
    rectangle(cancelX, buttonY, cancelX + cancelWidth, buttonY + saveHeight);

    const char* cancelText = "取消";
    int cancelTextW = textwidth(cancelText);
    outtextxy(cancelX + (cancelWidth - cancelTextW) / 2, buttonY + 12, cancelText);

    // 8. 绘制返回按钮
    draw_button2(20, 830, 100, 50, "返回");

    // 9. 绘制提示信息
    settextcolor(RGB(150, 150, 150));
    settextstyle(16, 0, "宋体");
    outtextxy(150, buttonY + saveHeight + 30, "提示：编号和姓名不可修改，其他信息修改后点击保存生效");
}
//修改sister界面功能
void update_edit_modify_sister()
{
    // 获取当前要修改的御坂
    people* current_sister = &misaka[current_misaka_num];

    // 1. 初始化临时数据（第一次进入时）
    static int initialized = 0;
    if (!initialized) {
        modify_temp_level = current_sister->level;
        strcpy(modify_temp_status, current_sister->status);
        modify_temp_health = current_sister->health;

        // 查找当前部门的索引
        modify_temp_dept_index = 0;
        for (int i = 0; i < 9; i++) {
            if (strcmp(current_sister->department, departments[i]) == 0) {
                modify_temp_dept_index = i;
                break;
            }
        }

        initialized = 1;
    }

    // 2. 处理返回按钮
    if (button(20, 830, 100, 50)) {
        currentscene = scene_edit_modify;
        initialized = 0;  // 重置初始化标志
        return;
    }

    // 3. 处理等级按钮点击（向下平移20）
    int levelX = 150 + 150;
    int levelY = 150 + 50 + 20 - 10 + 20 + 20;  // 原来基础上+20
    int levelBtnWidth = 60;
    int levelBtnHeight = 40;

    for (int i = 1; i <= 5; i++) {
        int btnX = levelX + (i - 1) * (levelBtnWidth + 10);
        if (button(btnX, levelY, levelBtnWidth, levelBtnHeight)) {
            // 添加防抖
            static int last_level_click[5] = { 0 };
            int current_time = GetTickCount();

            if (current_time - last_level_click[i - 1] > 300) {
                modify_current_field = 0;
                modify_temp_level = i;
                last_level_click[i - 1] = current_time;
            }
        }
    }

    // 4. 处理部门选择（向下平移20）
    int deptX = 150 + 150;
    int deptY = levelY + levelBtnHeight + 50 - 10;  // 原来基础上+20
    int deptWidth = 400;
    int deptHeight = 40;

    // 点击部门框
    if (button(deptX, deptY, deptWidth, deptHeight)) {
        // 添加防抖
        static int last_dept_click = 0;
        int current_time = GetTickCount();

        if (current_time - last_dept_click > 300) {
            modify_current_field = 1;
            modify_dept_dropdown_open = !modify_dept_dropdown_open;
            last_dept_click = current_time;
        }
    }

    // 处理下拉列表选择
    if (modify_dept_dropdown_open) {
        for (int i = 0; i < 9; i++) {
            int itemY = deptY + deptHeight + i * 30;
            if (button(deptX, itemY, deptWidth, 30)) {
                // 添加防抖
                static int last_item_click[9] = { 0 };
                int current_time = GetTickCount();

                if (current_time - last_item_click[i] > 300) {
                    modify_temp_dept_index = i;
                    modify_dept_dropdown_open = 0;
                    last_item_click[i] = current_time;
                }
            }
        }

        // 点击其他地方关闭下拉框
        if (msg.message == WM_LBUTTONDOWN &&
            !isArea(msg.x, msg.y, deptX, deptY, deptWidth, deptHeight + 9 * 30)) {
            modify_dept_dropdown_open = 0;
        }
    }

    // 5. 处理状态按钮点击（向下平移20）
    int statusX = 150 + 150;
    int statusY = deptY + deptHeight + (modify_dept_dropdown_open ? 270 : 50) - 10 + 20;  // 原来基础上+20
    int statusBtnWidth = 120;
    int statusBtnHeight = 40;

    const char* statusOptions[] = { "任务中", "空闲", "离线" };
    for (int i = 0; i < 3; i++) {
        int btnX = statusX + i * (statusBtnWidth + 15);
        if (button(btnX, statusY, statusBtnWidth, statusBtnHeight)) {
            // 添加防抖
            static int last_status_click[3] = { 0 };
            int current_time = GetTickCount();

            if (current_time - last_status_click[i] > 300) {
                modify_current_field = 2;
                strcpy(modify_temp_status, statusOptions[i]);
                last_status_click[i] = current_time;
            }
        }
    }

    // 6. 处理健康度滑块（向下平移20）
    int sliderX = 150 + 150;
    int sliderY = statusY + statusBtnHeight + 50 - 10 - 10;  // 原来基础上+20
    int sliderWidth = 300;
    int sliderHeight = 30;

    // 点击滑块区域
    if (button(sliderX, sliderY, sliderWidth, sliderHeight)) {
        // 添加防抖
        static int last_slider_click = 0;
        int current_time = GetTickCount();

        if (current_time - last_slider_click > 300) {
            modify_current_field = 3;
            // 计算点击位置的百分比
            int clickPos = msg.x - sliderX;
            if (clickPos < 0) clickPos = 0;
            if (clickPos > sliderWidth) clickPos = sliderWidth;
            modify_temp_health = (int)(clickPos * 100.0 / sliderWidth);
            last_slider_click = current_time;
        }
    }

    // 滑块拖拽 - 保持原有逻辑
    static int dragging_slider = 0;
    if (modify_current_field == 3) {
        if (msg.message == WM_LBUTTONDOWN &&
            isArea(msg.x, msg.y, sliderX, sliderY - 10, sliderWidth, sliderHeight + 20)) {
            dragging_slider = 1;
        }

        if (msg.message == WM_LBUTTONUP) {
            dragging_slider = 0;
        }

        if (dragging_slider) {
            int clickPos = msg.x - sliderX;
            if (clickPos < 0) clickPos = 0;
            if (clickPos > sliderWidth) clickPos = sliderWidth;
            modify_temp_health = (int)(clickPos * 100.0 / sliderWidth);
        }
    }

    // 7. 处理保存按钮（向下平移20）
    int saveX = 300;
    int saveY = sliderY + sliderHeight + 50 - 10;  // 原来基础上+20
    int saveWidth = 120;
    int saveHeight = 50;

    if (button(saveX, saveY, saveWidth, saveHeight)) {
        // 添加防抖
        static int last_save_click = 0;
        int current_time = GetTickCount();

        if (current_time - last_save_click > 300) {
            // 更新御坂数据
            current_sister->level = modify_temp_level;
            strcpy(current_sister->department, departments[modify_temp_dept_index]);
            strcpy(current_sister->status, modify_temp_status);
            current_sister->health = modify_temp_health;

            // 更新姓名中的等级信息（可选）
            char newName[30];
            sprintf(newName, "御坂%05d号", current_sister->number);
            strcpy(current_sister->name, newName);

            // 保存到文件
            save_to_file(misaka, misaka_count);

            // 返回上一界面
            currentscene = scene_edit_modify;
            initialized = 0;

            // 清空输入框状态
            strcpy(modify_input_buffer, "");
            modify_input_focus = 0;
            modify_error = 0;

            last_save_click = current_time;
        }
    }

    // 8. 处理取消按钮（向下平移20）
    int cancelX = 500;
    int cancelWidth = 120;

    if (button(cancelX, saveY, cancelWidth, saveHeight)) {
        // 添加防抖
        static int last_cancel_click = 0;
        int current_time = GetTickCount();

        if (current_time - last_cancel_click > 300) {
            currentscene = scene_edit_modify;
            initialized = 0;

            // 清空输入框状态
            strcpy(modify_input_buffer, "");
            modify_input_focus = 0;
            modify_error = 0;

            last_cancel_click = current_time;
        }
    }
}
//绘制编辑—修改界面
void draw_edit_modify()
{
    // 1. 绘制标题
    settextcolor(RGB(60, 60, 80));
    settextstyle(40, 0, "微软雅黑");
    setbkmode(TRANSPARENT);

    const char* title = "修改御坂妹妹信息";
    int titleWidth = textwidth(title);
    outtextxy((900 - titleWidth) / 2, 120, title);

    // 2. 绘制说明文字
    settextstyle(20, 0, "宋体");
    settextcolor(RGB(100, 100, 120));
    const char* instruction = "请输入要修改的御坂妹妹编号 (10001~)";
    int instWidth = textwidth(instruction);
    outtextxy((900 - instWidth) / 2, 200, instruction);

    // 3. 绘制输入框背景
    int inputX = 250;
    int inputY = 280;
    int inputWidth = 400;
    int inputHeight = 60;

    // 输入框背景
    if (modify_input_focus) {
        setfillcolor(RGB(255, 255, 240));  // 聚焦时亮色背景
        setlinecolor(RGB(70, 130, 180));   // 蓝色边框
        setlinestyle(PS_SOLID, 3);
    }
    else {
        setfillcolor(RGB(250, 250, 250));  // 普通灰色背景
        setlinecolor(RGB(180, 180, 180));
        setlinestyle(PS_SOLID, 2);
    }

    solidrectangle(inputX, inputY, inputX + inputWidth, inputY + inputHeight);
    rectangle(inputX, inputY, inputX + inputWidth, inputY + inputHeight);

    // 4. 绘制输入框文字
    settextstyle(28, 0, "宋体");
    if (strlen(modify_input_buffer) == 0 && !modify_input_focus) {
        // 提示文字
        settextcolor(RGB(180, 180, 180));
        outtextxy(inputX + 20, inputY + (inputHeight - 28) / 2, "请输入5位编号 (如: 10001)");
    }
    else {
        // 输入的文字
        settextcolor(RGB(50, 50, 50));

        // 创建显示文本（可能需要截断）
        char displayText[50];
        strcpy(displayText, modify_input_buffer);

        // 如果有焦点，添加闪烁光标
        if (modify_input_focus) {
            // 简单计算光标位置
            char temp[50];
            strcpy(temp, displayText);
            strcat(temp, "|");
            outtextxy(inputX + 20, inputY + (inputHeight - 28) / 2, temp);
        }
        else {
            outtextxy(inputX + 20, inputY + (inputHeight - 28) / 2, displayText);
        }
    }

    // 5. 绘制确定按钮
    int buttonX = 350;
    int buttonY = 380;
    int buttonWidth = 200;
    int buttonHeight = 60;

    setfillcolor(RGB(70, 130, 180));  // 蓝色按钮
    setlinecolor(RGB(50, 100, 150));
    setlinestyle(PS_SOLID, 2);
    solidrectangle(buttonX, buttonY, buttonX + buttonWidth, buttonY + buttonHeight);
    rectangle(buttonX, buttonY, buttonX + buttonWidth, buttonY + buttonHeight);

    // 按钮文字
    settextcolor(WHITE);
    settextstyle(28, 0, "微软雅黑");
    const char* buttonText = "确定";
    int btnTextWidth = textwidth(buttonText);
    outtextxy(buttonX + (buttonWidth - btnTextWidth) / 2,
        buttonY + (buttonHeight - 28) / 2, buttonText);

    // 6. 绘制错误提示
    if (modify_error) {
        settextcolor(RGB(220, 50, 50));
        settextstyle(18, 0, "宋体");
        const char* errorMsg = "错误：未找到该编号的御坂妹妹！";
        int errorWidth = textwidth(errorMsg);
        outtextxy((900 - errorWidth) / 2, 470, errorMsg);
    }

    // 7. 绘制返回按钮
    draw_button2(20, 830, 100, 50, "返回");
}
//编辑—修改界面功能
void update_edit_modify()
{
    // 0. 先检查返回按钮（这个应该在前面）
    if (button(20, 830, 100, 50)) {
        currentscene = scene_edit;
        // 重置状态
        strcpy(modify_input_buffer, "");
        modify_input_focus = 0;
        modify_error = 0;
        return;  // 直接返回，避免后面的处理
    }

    // 1. 检查鼠标点击 - 添加防抖机制
    static int last_click_time = 0;
    int current_time = GetTickCount();

    if (msg.message == WM_LBUTTONDOWN && current_time - last_click_time > 300) {
        int inputX = 250, inputY = 280, inputWidth = 400, inputHeight = 60;
        int buttonX = 350, buttonY = 380, buttonWidth = 200, buttonHeight = 60;

        // 点击输入框
        if (isArea(msg.x, msg.y, inputX, inputY, inputWidth, inputHeight)) {
            modify_input_focus = 1;  // 激活输入框
            modify_error = 0;        // 清除错误提示
            last_click_time = current_time;
        }
        // 点击确定按钮
        else if (isArea(msg.x, msg.y, buttonX, buttonY, buttonWidth, buttonHeight)) {
            // 验证输入
            if (strlen(modify_input_buffer) > 0) {
                int targetNumber = atoi(modify_input_buffer);

                // 验证编号范围
                if (targetNumber < 10001) {
                    modify_error = 1;  // 编号太小
                }
                else {
                    // 查找该编号的御坂妹妹
                    int foundIndex = -1;
                    for (int i = 0; i < misaka_count; i++) {
                        if (misaka[i].number == targetNumber) {
                            foundIndex = i;
                            break;
                        }
                    }

                    if (foundIndex != -1) {
                        // 找到御坂，跳转到修改界面
                        current_misaka_num = foundIndex;
                        currentscene = scene_edit_modify_sister;

                        // 清空输入框
                        strcpy(modify_input_buffer, "");
                        modify_input_focus = 0;
                        modify_error = 0;
                    }
                    else {
                        // 未找到，显示错误
                        modify_error = 1;
                    }
                }
            }
            last_click_time = current_time;
        }
        // 点击其他地方 - 添加区域排除
        else {
            // 排除返回按钮区域（已经在最前面处理了）
            if (!isArea(msg.x, msg.y, 20, 830, 100, 50)) {
                modify_input_focus = 0;  // 失焦
                last_click_time = current_time;
            }
        }
    }

    // 2. 处理键盘输入（当输入框聚焦时）
    if (modify_input_focus) {
        // 使用 EasyX 的键盘函数获取按键状态
        if (GetAsyncKeyState(VK_BACK) & 0x8000) {  // 退格键
            static int lastBackTime = 0;
            int currentTime = GetTickCount();

            // 防止重复触发（每200ms处理一次）
            if (currentTime - lastBackTime > 200) {
                int len = strlen(modify_input_buffer);
                if (len > 0) {
                    modify_input_buffer[len - 1] = '\0';
                }
                lastBackTime = currentTime;
            }
        }

        // 处理数字键（0-9）
        for (char ch = '0'; ch <= '9'; ch++) {
            if (GetAsyncKeyState(ch) & 0x8000) {
                static int lastKeyTime[10] = { 0 };
                int keyIndex = ch - '0';
                int currentTime = GetTickCount();

                // 防止重复触发
                if (currentTime - lastKeyTime[keyIndex] > 200) {
                    if (strlen(modify_input_buffer) < 10) {
                        int len = strlen(modify_input_buffer);
                        modify_input_buffer[len] = ch;
                        modify_input_buffer[len + 1] = '\0';
                    }
                    lastKeyTime[keyIndex] = currentTime;
                }
            }
        }

        // 点击其他地方失焦 - 使用WM_LBUTTONDOWN消息
        if (msg.message == WM_LBUTTONDOWN) {
            int inputX = 250, inputY = 280, inputWidth = 400, inputHeight = 60;
            int buttonX = 350, buttonY = 380, buttonWidth = 200, buttonHeight = 60;
            int returnX = 20, returnY = 830, returnWidth = 100, returnHeight = 50;

            // 检查是否点击了输入框、确定按钮或返回按钮以外的区域
            if (!isArea(msg.x, msg.y, inputX, inputY, inputWidth, inputHeight) &&
                !isArea(msg.x, msg.y, buttonX, buttonY, buttonWidth, buttonHeight) &&
                !isArea(msg.x, msg.y, returnX, returnY, returnWidth, returnHeight)) {
                modify_input_focus = 0;  // 失焦
            }
        }
    }
}
//绘制编辑—添加界面
void draw_edit_add()
{
    // 1. 绘制标题
    settextcolor(RGB(60, 60, 80));
    settextstyle(36, 0, "微软雅黑");
    setbkmode(TRANSPARENT);

    const char* title = "添加新御坂妹妹";
    int titleWidth = textwidth(title);
    outtextxy((900 - titleWidth) / 2, 60, title);

    // 2. 计算新编号（当前最大编号+1）
    int newNumber = 10001;
    if (misaka_count > 0) {
        // 找到最大编号
        for (int i = 0; i < misaka_count; i++) {
            if (misaka[i].number >= newNumber) {
                newNumber = misaka[i].number + 1;
            }
        }
    }

    // 3. 绘制基本信息区域
    int baseX = 150;
    int baseY = 150;
    int lineHeight = 50;

    settextstyle(24, 0, "宋体");

    // 编号（自动生成，不可修改）
    settextcolor(RGB(100, 100, 120));
    outtextxy(baseX, baseY, "新编号:");
    settextcolor(RGB(50, 50, 50));
    char numberStr[20];
    sprintf(numberStr, "%05d", newNumber);
    outtextxy(baseX + 150, baseY, numberStr);

    // 姓名（自动生成，不可修改）
    baseY += lineHeight;
    settextcolor(RGB(100, 100, 120));
    outtextxy(baseX, baseY, "姓    名:");
    settextcolor(RGB(50, 50, 50));
    char nameStr[30];
    sprintf(nameStr, "御坂%05d号", newNumber);
    outtextxy(baseX + 150, baseY, nameStr);

    // 4. 绘制等级选择区域
    baseY += lineHeight + 20;
    settextcolor(RGB(100, 100, 120));
    outtextxy(baseX, baseY, "能力等级:");

    // 等级选择按钮（1-5）
    int levelX = baseX + 150;
    int levelY = baseY - 10;
    int levelBtnWidth = 60;
    int levelBtnHeight = 40;

    for (int i = 1; i <= 5; i++) {
        int btnX = levelX + (i - 1) * (levelBtnWidth + 10);

        // 判断是否被选中
        if (add_current_field == 0 && add_temp_level == i) {
            setfillcolor(RGB(70, 130, 180));  // 选中状态
            setlinecolor(RGB(50, 100, 150));
        }
        else {
            setfillcolor(RGB(220, 220, 220));  // 未选中
            setlinecolor(RGB(180, 180, 180));
        }

        setlinestyle(PS_SOLID, 2);
        solidrectangle(btnX, levelY, btnX + levelBtnWidth, levelY + levelBtnHeight);
        rectangle(btnX, levelY, btnX + levelBtnWidth, levelY + levelBtnHeight);

        // 等级文字
        settextcolor(WHITE);
        settextstyle(20, 0, "微软雅黑");
        char levelStr[10];
        sprintf(levelStr, "LV.%d", i);
        int textW = textwidth(levelStr);
        outtextxy(btnX + (levelBtnWidth - textW) / 2, levelY + 8, levelStr);

        // 等级描述
        settextstyle(14, 0, "宋体");
        const char* levelDesc[] = { "", "低能力者", "异能力者", "强能力者", "大能力者", "超能力者" };
        settextcolor(RGB(100, 100, 120));
        if (i == add_temp_level) {
            int descW = textwidth(levelDesc[i]);
            outtextxy(btnX + (levelBtnWidth - descW) / 2, levelY + levelBtnHeight + 5, levelDesc[i]);
        }
    }

    // 5. 绘制部门选择区域
    baseY = levelY + levelBtnHeight + 50;
    settextcolor(RGB(100, 100, 120));
    settextstyle(24, 0, "宋体");
    outtextxy(baseX, baseY, "所属部门:");

    // 部门选择框
    int deptX = baseX + 150;
    int deptY = baseY - 10;
    int deptWidth = 400;
    int deptHeight = 40;

    // 部门框背景
    if (add_current_field == 1) {
        setfillcolor(RGB(255, 255, 240));
        setlinecolor(RGB(70, 130, 180));
    }
    else {
        setfillcolor(RGB(250, 250, 250));
        setlinecolor(RGB(180, 180, 180));
    }
    solidrectangle(deptX, deptY, deptX + deptWidth, deptY + deptHeight);
    rectangle(deptX, deptY, deptX + deptWidth, deptY + deptHeight);

    // 部门文字
    settextcolor(RGB(50, 50, 50));
    settextstyle(20, 0, "宋体");
    outtextxy(deptX + 10, deptY + 8, departments[add_temp_dept_index]);

    // 下拉箭头
    setfillcolor(RGB(150, 150, 150));
    solidrectangle(deptX + deptWidth - 35, deptY + 10,
        deptX + deptWidth - 10, deptY + deptHeight - 10);

    // 下拉列表（如果打开）
    if (add_dept_dropdown_open) {
        setfillcolor(RGB(255, 255, 255));
        setlinecolor(RGB(200, 200, 200));
        int dropdownHeight = 9 * 30;  // 最多显示9个部门
        solidrectangle(deptX, deptY + deptHeight, deptX + deptWidth, deptY + deptHeight + dropdownHeight);
        rectangle(deptX, deptY + deptHeight, deptX + deptWidth, deptY + deptHeight + dropdownHeight);

        settextcolor(RGB(50, 50, 50));
        for (int i = 0; i < 9; i++) {
            int itemY = deptY + deptHeight + i * 30;

            // 鼠标悬停效果
            if (isArea(msg.x, msg.y, deptX, itemY, deptWidth, 30)) {
                setfillcolor(RGB(240, 240, 255));
                solidrectangle(deptX, itemY, deptX + deptWidth, itemY + 30);
            }

            // 当前选中项
            if (i == add_temp_dept_index) {
                setfillcolor(RGB(230, 240, 255));
                solidrectangle(deptX, itemY, deptX + deptWidth, itemY + 30);
            }

            outtextxy(deptX + 10, itemY + 5, departments[i]);
        }
    }

    // 6. 绘制状态选择区域
    baseY = deptY + deptHeight + (add_dept_dropdown_open ? 270 : 50);
    settextcolor(RGB(100, 100, 120));
    settextstyle(24, 0, "宋体");
    outtextxy(baseX, baseY, "初始状态:");

    // 状态选择按钮
    int statusX = baseX + 150;
    int statusY = baseY - 10;
    int statusBtnWidth = 120;
    int statusBtnHeight = 40;

    const char* statusOptions[] = { "任务中", "空闲", "离线" };
    COLORREF statusColors[] = { RGB(220, 50, 50), RGB(50, 180, 50), RGB(120, 120, 120) };

    for (int i = 0; i < 3; i++) {
        int btnX = statusX + i * (statusBtnWidth + 15);

        // 判断是否被选中
        if (add_current_field == 2 && strcmp(add_temp_status, statusOptions[i]) == 0) {
            setfillcolor(statusColors[i]);
            setlinecolor(RGB(50, 50, 50));
        }
        else {
            setfillcolor(RGB(220, 220, 220));
            setlinecolor(RGB(180, 180, 180));
        }

        solidrectangle(btnX, statusY, btnX + statusBtnWidth, statusY + statusBtnHeight);
        rectangle(btnX, statusY, btnX + statusBtnWidth, statusY + statusBtnHeight);

        // 状态文字
        settextcolor(WHITE);
        settextstyle(20, 0, "微软雅黑");
        int textW = textwidth(statusOptions[i]);
        outtextxy(btnX + (statusBtnWidth - textW) / 2, statusY + 8, statusOptions[i]);
    }

    // 7. 绘制健康度输入区域
    baseY = statusY + statusBtnHeight + 50;
    settextcolor(RGB(100, 100, 120));
    settextstyle(24, 0, "宋体");
    outtextxy(baseX, baseY, "健康度:");

    // 健康度输入框
    int healthX = baseX + 150;
    int healthY = baseY - 10;
    int healthWidth = 200;
    int healthHeight = 40;

    // 输入框背景
    if (add_current_field == 3 || add_health_focus) {
        setfillcolor(RGB(255, 255, 240));
        setlinecolor(RGB(70, 130, 180));
        setlinestyle(PS_SOLID, 3);
    }
    else {
        setfillcolor(RGB(250, 250, 250));
        setlinecolor(RGB(180, 180, 180));
        setlinestyle(PS_SOLID, 2);
    }

    solidrectangle(healthX, healthY, healthX + healthWidth, healthY + healthHeight);
    rectangle(healthX, healthY, healthX + healthWidth, healthY + healthHeight);

    // 输入框文字
    settextstyle(22, 0, "宋体");
    if (strlen(add_input_health) == 0 && !add_health_focus) {
        // 提示文字
        settextcolor(RGB(180, 180, 180));
        outtextxy(healthX + 15, healthY + (healthHeight - 22) / 2, "请输入1-100");
    }
    else {
        // 输入的文字
        settextcolor(RGB(50, 50, 50));

        char displayText[50];
        strcpy(displayText, add_input_health);

        // 如果有焦点，添加闪烁光标
        if (add_health_focus) {
            char temp[50];
            strcpy(temp, displayText);
            strcat(temp, "|");
            outtextxy(healthX + 15, healthY + (healthHeight - 22) / 2, temp);
        }
        else {
            outtextxy(healthX + 15, healthY + (healthHeight - 22) / 2, displayText);
        }
    }

    // 健康度提示文字
    settextcolor(RGB(150, 150, 150));
    settextstyle(16, 0, "宋体");
    outtextxy(healthX + healthWidth + 20, healthY + 10, "(1-100之间)");

    // 8. 绘制操作按钮
    int buttonY = healthY + healthHeight + 50;

    // 添加按钮
    int addX = 300;
    int addWidth = 120;
    int addHeight = 50;

    setfillcolor(RGB(70, 180, 70));
    setlinecolor(RGB(50, 140, 50));
    solidrectangle(addX, buttonY, addX + addWidth, buttonY + addHeight);
    rectangle(addX, buttonY, addX + addWidth, buttonY + addHeight);

    settextcolor(WHITE);
    settextstyle(24, 0, "微软雅黑");
    const char* addText = "添加";
    int addTextW = textwidth(addText);
    outtextxy(addX + (addWidth - addTextW) / 2, buttonY + 12, addText);

    // 取消按钮
    int cancelX = 500;
    int cancelWidth = 120;

    setfillcolor(RGB(220, 100, 100));
    setlinecolor(RGB(180, 70, 70));
    solidrectangle(cancelX, buttonY, cancelX + cancelWidth, buttonY + addHeight);
    rectangle(cancelX, buttonY, cancelX + cancelWidth, buttonY + addHeight);

    const char* cancelText = "取消";
    int cancelTextW = textwidth(cancelText);
    outtextxy(cancelX + (cancelWidth - cancelTextW) / 2, buttonY + 12, cancelText);

    // 9. 绘制返回按钮
    draw_button2(20, 830, 100, 50, "返回");

    // 10. 绘制提示信息
    settextcolor(RGB(150, 150, 150));
    settextstyle(16, 0, "宋体");
    outtextxy(150, buttonY + addHeight + 30, "提示：编号和姓名自动生成，请设置其他信息后点击添加");
}
//编辑—添加界面功能
void update_edit_add()
{
    // 0. 先检查返回按钮
    if (button(20, 830, 100, 50)) {
        currentscene = scene_edit;
        // 重置状态
        strcpy(add_input_health, "");
        add_temp_level = 1;
        add_temp_dept_index = 0;
        strcpy(add_temp_status, "空闲");
        add_dept_dropdown_open = 0;
        add_current_field = 0;
        add_health_focus = 0;
        return;
    }

    // 1. 计算新编号
    int newNumber = 10001;
    if (misaka_count > 0) {
        for (int i = 0; i < misaka_count; i++) {
            if (misaka[i].number >= newNumber) {
                newNumber = misaka[i].number + 1;
            }
        }
    }

    // 2. 处理等级按钮点击
    int levelX = 150 + 150;
    int levelY = 150 + 50 + 20 - 10 + 50;
    int levelBtnWidth = 60;
    int levelBtnHeight = 40;

    for (int i = 1; i <= 5; i++) {
        int btnX = levelX + (i - 1) * (levelBtnWidth + 10);
        if (button(btnX, levelY, levelBtnWidth, levelBtnHeight)) {
            add_current_field = 0;
            add_temp_level = i;
            add_dept_dropdown_open = 0;  // 关闭部门下拉框
            add_health_focus = 0;        // 关闭健康度输入框焦点
        }
    }

    // 3. 处理部门选择
    int deptX = 150 + 150;
    int deptY = levelY + levelBtnHeight + 50 - 10;
    int deptWidth = 400;
    int deptHeight = 40;

    // 使用静态变量防止重复触发
    static int dept_last_click = 0;

    // 点击部门框
    if (button(deptX, deptY, deptWidth, deptHeight)) {
        // 防止在同一位置快速重复点击
        static int last_click_time = 0;
        int current_time = GetTickCount();

        if (current_time - last_click_time > 300) {  // 300ms防抖
            add_current_field = 1;
            add_dept_dropdown_open = !add_dept_dropdown_open;
            add_health_focus = 0;  // 关闭健康度输入框焦点
            last_click_time = current_time;
        }
    }

    // 处理下拉列表选择
    if (add_dept_dropdown_open) {
        // 先处理下拉列表项点击
        int item_clicked = 0;
        for (int i = 0; i < 9; i++) {
            int itemY = deptY + deptHeight + i * 30;
            if (button(deptX, itemY, deptWidth, 30)) {
                add_temp_dept_index = i;
                add_dept_dropdown_open = 0;
                item_clicked = 1;
                break;  // 点击一项后就退出
            }
        }

        // 如果没有点击下拉项，检查是否点击了其他地方
        if (!item_clicked && msg.message == WM_LBUTTONDOWN) {
            // 点击区域检查：排除部门框本身和下拉列表区域
            int dropdown_bottom = deptY + deptHeight + 9 * 30;
            if (!isArea(msg.x, msg.y, deptX, deptY, deptWidth, dropdown_bottom - deptY)) {
                // 点击了其他区域，关闭下拉框
                add_dept_dropdown_open = 0;
            }
        }
    }

    // 4. 处理状态按钮点击
    int statusX = 150 + 150;
    int statusY = deptY + deptHeight + (add_dept_dropdown_open ? 270 : 50) - 10;
    int statusBtnWidth = 120;
    int statusBtnHeight = 40;

    const char* statusOptions[] = { "任务中", "空闲", "离线" };
    for (int i = 0; i < 3; i++) {
        int btnX = statusX + i * (statusBtnWidth + 15);
        if (button(btnX, statusY, statusBtnWidth, statusBtnHeight)) {
            add_current_field = 2;
            strcpy(add_temp_status, statusOptions[i]);
            add_dept_dropdown_open = 0;  // 关闭部门下拉框
            add_health_focus = 0;        // 关闭健康度输入框焦点
        }
    }

    // 5. 处理健康度输入框
    int healthX = 150 + 150;
    int healthY = statusY + statusBtnHeight + 50 - 10;
    int healthWidth = 200;
    int healthHeight = 40;

    // 点击健康度输入框
    if (button(healthX, healthY, healthWidth, healthHeight)) {
        add_current_field = 3;
        add_health_focus = 1;
        add_dept_dropdown_open = 0;  // 关闭部门下拉框
    }

    // 处理健康度键盘输入
    if (add_health_focus) {
        // 处理退格键
        if (GetAsyncKeyState(VK_BACK) & 0x8000) {
            static int lastBackTime = 0;
            int currentTime = GetTickCount();

            if (currentTime - lastBackTime > 200) {
                int len = strlen(add_input_health);
                if (len > 0) {
                    add_input_health[len - 1] = '\0';
                }
                lastBackTime = currentTime;
            }
        }

        // 处理数字键（0-9）
        for (char ch = '0'; ch <= '9'; ch++) {
            if (GetAsyncKeyState(ch) & 0x8000) {
                static int lastKeyTime[10] = { 0 };
                int keyIndex = ch - '0';
                int currentTime = GetTickCount();

                if (currentTime - lastKeyTime[keyIndex] > 200) {
                    if (strlen(add_input_health) < 3) {  // 最多3位数（100）
                        int len = strlen(add_input_health);
                        add_input_health[len] = ch;
                        add_input_health[len + 1] = '\0';
                    }
                    lastKeyTime[keyIndex] = currentTime;
                }
            }
        }

        // 点击其他地方失焦 - 使用更精确的检测
        if (msg.message == WM_LBUTTONDOWN) {
            // 检查是否点击了健康度输入框以外的区域
            // 需要排除：健康度输入框、添加按钮、取消按钮、返回按钮
            int health_area = isArea(msg.x, msg.y, healthX, healthY, healthWidth, healthHeight);
            int add_area = isArea(msg.x, msg.y, 300, healthY + healthHeight + 50, 120, 50);
            int cancel_area = isArea(msg.x, msg.y, 500, healthY + healthHeight + 50, 120, 50);
            int return_area = isArea(msg.x, msg.y, 20, 830, 100, 50);

            if (!health_area && !add_area && !cancel_area && !return_area) {
                add_health_focus = 0;
            }
        }
    }

    // 6. 处理添加按钮
    int addX = 300;
    int addY = healthY + healthHeight + 50;
    int addWidth = 120;
    int addHeight = 50;

    if (button(addX, addY, addWidth, addHeight)) {
        // 验证健康度输入
        if (strlen(add_input_health) > 0) {
            int healthValue = atoi(add_input_health);

            // 验证健康度范围
            if (healthValue >= 1 && healthValue <= 100) {
                // 检查数组是否已满
                if (misaka_count < MAX_MISAKA) {
                    // 创建新御坂妹妹
                    people newSister;
                    newSister.number = newNumber;
                    newSister.level = add_temp_level;

                    // 生成姓名
                    sprintf(newSister.name, "御坂%05d号", newNumber);

                    // 设置部门
                    strcpy(newSister.department, departments[add_temp_dept_index]);

                    // 设置状态
                    strcpy(newSister.status, add_temp_status);

                    // 设置健康度
                    newSister.health = healthValue;

                    // 添加到数组
                    misaka[misaka_count] = newSister;
                    misaka_count++;

                    // 保存到文件
                    save_to_file(misaka, misaka_count);

                    // 显示添加成功消息
                    MessageBox(GetHWnd(), "御坂妹妹添加成功！", "添加成功", MB_OK | MB_ICONINFORMATION);

                    // 重置状态并返回编辑菜单
                    currentscene = scene_edit;
                    strcpy(add_input_health, "");
                    add_temp_level = 1;
                    add_temp_dept_index = 0;
                    strcpy(add_temp_status, "空闲");
                    add_dept_dropdown_open = 0;
                    add_current_field = 0;
                    add_health_focus = 0;
                }
                else {
                    MessageBox(GetHWnd(), "御坂妹妹数量已达上限，无法添加！", "添加失败", MB_OK | MB_ICONERROR);
                }
            }
            else {
                MessageBox(GetHWnd(), "健康度必须在1-100之间！", "输入错误", MB_OK | MB_ICONWARNING);
            }
        }
        else {
            MessageBox(GetHWnd(), "请输入健康度！", "输入错误", MB_OK | MB_ICONWARNING);
        }
    }

    // 7. 处理取消按钮
    int cancelX = 500;
    int cancelWidth = 120;

    if (button(cancelX, addY, cancelWidth, addHeight)) {
        currentscene = scene_edit;

        // 重置状态
        strcpy(add_input_health, "");
        add_temp_level = 1;
        add_temp_dept_index = 0;
        strcpy(add_temp_status, "空闲");
        add_dept_dropdown_open = 0;
        add_current_field = 0;
        add_health_focus = 0;
    }
}
int main()
{
	initgraph(900,900);
    init();
    //帧率控制
    const clock_t FPS = 1000 / 60;
    int starttime = 0;
    int frametime = 0;//实际运行时间
	while (currentscene != scene_exit)
	{
        starttime = clock();
        while(peekmessage(&msg,EX_MOUSE)){}
		//双缓冲（绘图在双缓冲之间）
		BeginBatchDraw();
		//清屏放在画图前
		cleardevice();
        putimage(0, 0, &img_bk);
        //状态机控制
        switch (currentscene)
        {
        case scene_menu:
            draw_menu();
            break;
        case scene_edit:
            draw_edit();
            break;
        case scene_edit_modify:
            draw_edit_modify();
            break;
        case scene_edit_modify_sister:
            draw_edit_modify_sister();
            break;
        case scene_edit_add:
            draw_edit_add();
            break;
        case scene_query:
            draw_query();
            break;
        case scene_query_administrators:
            draw_query_administrators();
            break;
        case scene_query_sister:
             draw_query_sister();
             break;
        case scene_query_sister_one:
            draw_query_sister_one(misaka[current_misaka_num]);
            break;
        case scene_administrator_misaka:
            draw_administrator_misaka();
            break;
        case scene_administrator_misaka_misaka:
            draw_administrator_misaka_misaka();
            break;
        case scene_administrator_yifang:
            draw_administrator_yifang();
            break;
        }
		EndBatchDraw();
        switch (currentscene)
        {
        case scene_menu:
            update_menu();
            break;
        case scene_edit:
            update_edit();
            break;
        case scene_edit_modify:
            update_edit_modify();
            break;
        case scene_edit_modify_sister:
            update_edit_modify_sister();
            break;
        case scene_edit_add:
            update_edit_add();
            break;
        case scene_query:
            update_query();
            break;
        case scene_query_administrators:
            update_query_administrators();
            break;
        case scene_query_sister:
            update_query_sister();
            break;
        case scene_query_sister_one:
            update_query_sister_one();
            break;
        case scene_administrator_misaka:
            update_administrator_misaka();
            break;
        case scene_administrator_misaka_misaka:
            update_administrator_misaka_misaka();
            break;
        case scene_administrator_yifang:
            update_administrator_yifang();
            break;
        }
        //帧率控制
        frametime = clock() - starttime;
        if (frametime <= FPS)
        {
            Sleep(FPS - frametime);
        }
	}
    closegraph();
	return 0;
}