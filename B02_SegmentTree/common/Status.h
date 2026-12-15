#pragma once

enum Status{OK,ERR_RANGE,ERR_NO_TICKET,ERR_INVALID,ERR_IO};
//OK:操作成功，RANGE：车站区间错误，TICKET：票不够了，INVALID：参数非法，IO：文件读写问题
