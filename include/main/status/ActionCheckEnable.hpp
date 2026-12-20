#pragma once
#include <globaldefs.h>

namespace status
{
    struct CharacterStatus;
    struct UseActionParam;

    // DQ VI (iOS ActionCheckEnable): whether an action has any effect now; the number is the action index
    struct ActionCheckEnable {
        static bool isMoving(CharacterStatus* target);
        static bool checkExecEnable(UseActionParam* useActionParam);
        static bool checkSENTOUTOKUGI_TSUNAMI_117(UseActionParam* useActionParam);
        static bool checkSENTOUTOKUGI_HIBASHIRA_118(UseActionParam* useActionParam);
        static bool checkSENTOUTOKUGI_MAGUMA_119(UseActionParam* useActionParam);
        static bool checkSENTOUTOKUGI_JIWARE_120(UseActionParam* useActionParam);
        static bool checkSENTOUTOKUGI_JIHIBIKI_121(UseActionParam* useActionParam);
        static bool checkSENTOUTOKUGI_GURANDOKUROSU_125(UseActionParam* useActionParam);
        static bool checkSENTOUTOKUGI_MADANTE_126(UseActionParam* useActionParam);
        static bool checkSENTOUTOKUGI_GUNTAIYOBI_152(UseActionParam* useActionParam);
        static bool checkTUJOJUMON_HOIMI_171(UseActionParam* useActionParam);
        static bool checkTUJOJUMON_BEHOIMI_172(UseActionParam* useActionParam);
        static bool checkTUJOJUMON_BEHOMA_173(UseActionParam* useActionParam);
        static bool checkTUJOJUMON_BEHOMARAA_174(UseActionParam* useActionParam);
        static bool checkTUJOJUMON_BEHOMAZUN_175(UseActionParam* useActionParam);
        static bool checkTUJOJUMON_KIARII_176(UseActionParam* useActionParam);
        static bool checkTUJOJUMON_ZAORARU_177(UseActionParam* useActionParam);
        static bool checkTUJOJUMON_ZAORIKU_178(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_YAKUSOU_342(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_DOKUKESHISOU_343(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_SEKAIJUNOHA_346(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_SEKAIJUNOSHIZUKU_347(UseActionParam* useActionParam);
        static bool checkSENTOUITEM_SEKAIJUNOSHIZUKU_296(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_MAHOUNOSEISUI_348(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_CHIKARANOTANE_349(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_SUBAYASANOTANE_350(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_KASHIKOSANOTANE_351(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_MAMORINOTANE_352(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_INOCHINOKINOMI_353(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_FUSHIGINAKINOMI_354(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_UTSUKUSHISOU_355(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_AMOORUNOMIZU_356(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_MONSUTAAZUKAN_359(UseActionParam* useActionParam);
        static bool checkTSUUJOUSHIYOU_MAHOUNOJUUTAN_367(UseActionParam* useActionParam);
        static bool checkASOBI_NIGAOGAO_437(UseActionParam* useActionParam);
        static bool checkASOBI_WARUIASOBI_439(UseActionParam* useActionParam);
        static bool checkASOBI_URANAI_456(UseActionParam* useActionParam);
        static bool checkASOBI_ARINOSUSAGASHI_459(UseActionParam* useActionParam);
        static bool checkASOBI_ATARASHIIJUMON2_463(UseActionParam* useActionParam);
        static bool checkASOBI_OMAMAGOTO_464(UseActionParam* useActionParam);
        static bool checkASOBI_SUKAATOMEKURI_465(UseActionParam* useActionParam);
        static bool checkTUIKAKOUDOU_MANEMANEHATSUDOU_503(UseActionParam* useActionParam);
        static bool checkTUIKAKOUDOU_SEIREINOUTAKOUKA_502(UseActionParam* useActionParam);
        static bool checkSENTOUTOKUGI_MEGAZARUDANSU_088(UseActionParam* useActionParam);
    };
} // namespace status
