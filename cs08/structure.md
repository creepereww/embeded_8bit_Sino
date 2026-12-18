
Src/
├── 驱动层（硬件操作）：
│   ├── adc_drv.c/h       # ADC采样驱动（电池电压、烟弹阻值检测）
│   ├── gpio.c/h          # GPIO初始化及配置（包括外部中断、低功耗模式IO设置）
│   ├── pwm_drv.c/h       # PWM驱动（控制加热丝占空比）
│   ├── spi_drv.c/h       # SPI驱动（控制RGB灯）
│   ├── timer_drv.c/h     # 定时器驱动（1ms基准时钟）
│   ├── key.c/h           # 按键检测驱动
│   └── led.c/h           # LED控制（呼吸灯、闪烁等效果）
│
├── 核心逻辑层：
│   ├── main.c            # 主函数（程序入口，初始化+主循环）
│   ├── myDefine.h        # 系统状态定义（关键结构体SYS_STATE、枚举类型）
│   ├── calcworkmode.h    # 工作模式计算（根据状态切换模式）
│   └── interface.h       # 界面显示接口（LCD显示逻辑）
│
├── 显示模块（OLED）：
│   └── oled/
│       ├── fount.c/h     # 字库（数字、字母、图标等显示数据）
│       └── lcd.c/h       # LCD驱动（初始化、清屏、刷新、显示函数）
│
└── 系统支持：
    ├── py32f002b_hal_msp.c # HAL库底层初始化（ADC、GPIO等外设MSP）
    ├── py32f002b_it.c      # 中断处理（未实现具体逻辑）
    └── system_py32f002b.c  # 系统时钟配置（HSI/HSE配置）

1. 系统状态管理（myDefine.h）
整个工程的“数据中心”，定义了系统运行的关键状态：

SYS_STATE结构体：包含1ms定时器（timer1ms）、休眠计时（sleeptime1ms）、吸烟计时（smoketime1ms）、电池电量（batPersent）、烟弹阻值（resValue）、当前工作模式（workmode）等核心参数。
枚举类型：
eKEY_VALUE：按键值（短按1-7次、长按）。
eWORK_MODE：工作模式（如吸烟模式MODE_SMOKE、低电量MODE_HEATE_POWER_LOW、充电完成MODE_CHARGE_FULL等）。
重点：所有模块的交互都围绕gs_sysState全局变量（SYS_STATE类型）展开，通过修改其中的参数实现状态同步（例如ADC采样更新电池电压，主循环根据workmode切换显示）。


2. 主函数流程（main.c）
程序入口，核心流程如下：
int main(void) {
    HAL_Init();             // HAL库初始化
    外设初始化();          // GPIO、PWM、LCD、ADC、定时器等
    初始状态配置();        // 电池电压采样、默认功率设置等
    while (1) {
        状态检测();        // 按键、充电、吸烟状态等
        工作模式处理();    // 根据gs_sysState.workmode执行不同逻辑（如充电显示、异常报警）
        显示更新();        // LCD和LED状态刷新
        低功耗管理();      // 休眠计时，超时进入低功耗模式
    }
}

关键逻辑：
初始化阶段完成所有外设（LCD、PWM、ADC等）的启动。
主循环中持续检测按键（GetKeyValue）、充电状态（GetChargeState）、吸烟状态（GetSmokeState）等，更新gs_sysState。
根据workmode调用不同处理函数（如低电量时显示报警，充电完成时显示满电）。

3. ADC采样与电池/烟弹检测（adc_drv.c/h）
负责获取设备的关键传感器数据：

GetVBat()：通过ADC采样获取电池电压（公式：1200.0*4096/APP_ADCConvert(ADC_CHANNEL_VCC)）。
GetResValue()：检测烟弹阻值（通过加热丝检测电源的开关控制采样）。
calcBatPersent()：根据电池电压计算电量百分比（具体算法未展示，但可能是查表或线性转换）。
重点：电池电压和烟弹阻值是判断设备是否正常工作的关键（如电压低于3.2V进入低电量模式，阻值异常检测短路）。

4. 加热控制（pwm_drv.c/h）
通过PWM控制加热丝的功率：

PWMInit()：初始化PWM定时器。
setPWMValue(uint8_t persent)：设置PWM占空比（例如setPWMValue(100)全功率加热）。
主循环中根据PausePersent（加热占空比）动态调整，PausePersent由setPower（设定功率）和烟弹阻值计算得出（公式：100*setPower/(maxpowervBAT?/resValue)）。
重点：加热控制需要结合电池电压和烟弹阻值，避免过流或短路（代码中通过检测电压骤降判断短路maxpowervBAT < vBAT-800）。

5. 显示模块（oled目录）
负责LCD的内容显示，核心文件：

lcd.c/h：LCD底层驱动（初始化、清屏、刷新），提供Show12X24Ascii等显示函数。
fount.c/h：字库文件，存储数字（shuzi_12x24）、字母（hello、power）、图标（lock_smoll小锁图标）等显示所需的点阵数据。
重点：显示内容与gs_sysState强关联（如UI_Main(gs_sysState.batNomber)显示电池格数，UI_Powerlow()显示低电量提示）。

6. LED控制（led.c/h）
控制RGB灯的效果（呼吸灯、闪烁等）：

AllLedOff()：关闭所有LED。
ALLLedShock(uint8_t times)：LED闪烁（用于异常报警，如短路时闪烁3次）。
LedBreathOneColor()：单色呼吸灯（用于正常状态提示）。
重点：LED状态与工作模式同步（如充电时绿色常亮，低电量时红色闪烁）。


理解工程的关键点
状态机设计：整个程序通过eWORK_MODE枚举实现状态切换，主循环根据gs_sysState.workmode执行不同逻辑（如case MODE_CHARGE_ING处理充电中的显示和计时）。
全局状态管理：所有模块通过gs_sysState结构体共享数据（如ADC更新电池电压，显示模块读取batPersent显示电量）。
异常处理：包含低电量（MODE_HEATE_POWER_LOW）、短路（MODE_HEATE_SHORT_CIRCUIT）、超时（MODE_HEATE_OVER_TIME）等异常模式，通过LED闪烁和LCD提示报警。
低功耗设计：通过sleeptime1ms计时，超时后可能进入低功耗模式（代码中stopmodeIO()函数用于配置低功耗IO状态）。

快速入手建议
先看myDefine.h：理解SYS_STATE结构体和eWORK_MODE枚举，掌握系统核心参数和状态。
调试main.c主循环：跟踪gs_sysState的变化，观察工作模式如何切换（如插入USB时从MODE_NONE切换到MODE_CHARGE_IN）。
关注关键函数调用链：例如吸烟触发时，GetSmokeState()检测到吸烟状态→更新smoketime1ms→计算PausePersent→setPWMValue()控制加热→UI_Main()更新显示。
结合硬件原理图：确认GPIO定义（如GetUsbState()对应GPIOB_PIN4）、ADC通道（ADC_CHANNEL_VCC）等，理解传感器与代码的映射关系。
通过以上步骤，可以快速抓住工程的核心逻辑和模块交互，逐步深入细节。