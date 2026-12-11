namespace OrionEngine_Scripting_CSharp.Types
{
    public enum OELogLevel : int
    {
        DEBUG = 0,
        INFO = 1 ,
        WARNING = 2,
        ERR = 3,
        FATAL = 4
    }

    public enum OEAssetType : int
    {
        OE_ASSET_TYPE_UNKNOWN = 0,
        OE_ASSET_TYPE_MESH = 1,
        OE_ASSET_TYPE_MATERIAL = 2,
        OE_ASSET_TYPE_TEXTURE = 3
    }

    public enum OEKeyCodes : int
    {
        OE_KEY_UNKNOWN = 0,

        OE_KEY_SPACE = 1,
        OE_KEY_ESCAPE = 2,
        OE_KEY_ENTER = 3,
        OE_KEY_TAB = 4,
        OE_KEY_SHIFT = 5,
        OE_KEY_CTRL = 6,
        OE_KEY_ALT = 7,

        OE_KEY_UP = 8,
        OE_KEY_DOWN = 9,
        OE_KEY_LEFT = 10,
        OE_KEY_RIGHT = 11,

        OE_KEY_0 = 12,
        OE_KEY_1 = 13,
        OE_KEY_2 = 14,
        OE_KEY_3 = 15,
        OE_KEY_4 = 16,
        OE_KEY_5 = 17,
        OE_KEY_6 = 18,
        OE_KEY_7 = 19,
        OE_KEY_8 = 20,
        OE_KEY_9 = 21,

        OE_KEY_A = 22,
        OE_KEY_B = 23,
        OE_KEY_C = 24,
        OE_KEY_D = 25,
        OE_KEY_E = 26,
        OE_KEY_F = 27,
        OE_KEY_G = 28,
        OE_KEY_H = 29,
        OE_KEY_I = 30,
        OE_KEY_J = 31,
        OE_KEY_K = 32,
        OE_KEY_L = 33,
        OE_KEY_M = 34,
        OE_KEY_N = 35,
        OE_KEY_O = 36,
        OE_KEY_P = 37,
        OE_KEY_Q = 38,
        OE_KEY_R = 39,
        OE_KEY_S = 40,
        OE_KEY_T = 41,
        OE_KEY_U = 42,
        OE_KEY_V = 43,
        OE_KEY_W = 44,
        OE_KEY_X = 45,
        OE_KEY_Y = 46,
        OE_KEY_Z = 47
    }

    public enum OEMouseButton : int
    {
        OE_MOUSE_BUTTON_1 = 0,
        OE_MOUSE_BUTTON_2 = 1,
        OE_MOUSE_BUTTON_3 = 2,
        OE_MOUSE_BUTTON_4 = 3,
        OE_MOUSE_BUTTON_5 = 4,
        OE_MOUSE_BUTTON_6 = 5,
        OE_MOUSE_BUTTON_7 = 6,
        OE_MOUSE_BUTTON_8 = 7,

        OE_MOUSE_BUTTON_LEFT = OE_MOUSE_BUTTON_1,
        OE_MOUSE_BUTTON_RIGHT = OE_MOUSE_BUTTON_2,
        OE_MOUSE_BUTTON_MIDDLE = OE_MOUSE_BUTTON_3
    }
}