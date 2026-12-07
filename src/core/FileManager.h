#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Models.h"

namespace FileManager {
    bool loadAll(DormData &data);
    bool saveAll(const DormData &data);
}

#endif // FILEMANAGER_H
