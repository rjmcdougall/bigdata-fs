#include "vm_basic_types.h"
typedef uint64 FS_FileHandleID;
#define SECTOR_SIZE 512
typedef uint32 VMK_ReturnStatus;
typedef void *Async_Token;

#define VMK_OK        0
#define VMK_FAILURE   1
#define VMK_BAD_PARAM 2
#define VMK_NOT_FOUND 3

#define SCSI_MAX_CMD_LEN 16
typedef uint64 FSS_ObjectID;
typedef enum FS_FileType {
   FS_TYPE_UNKNOWN,
   FS_TYPE_REGULAR_FILE,
   FS_TYPE_DIRECTORY,
   FS_TYPE_BLOCK_DEVICE,
   FS_TYPE_CHARACTER_DEVICE,
   FS_TYPE_SYMLINK,
   FS_TYPE_SOCKET,
   FS_TYPE_FIFO,
   FS_TYPE_RAWDISK_MAPPING,
   FS_TYPE_ROR,
   FS_TYPE_SPECIAL_FILE,
} FS_FileType;
typedef struct FS_FileAttributes {
   FS_FileType          type;
   uint32               mode;
   uint64		length;
} FS_FileAttributes;

#define FILEATTR_SET_LENGTH		0x01
#define FILEATTR_UNSAFE_PREALLOCATE	0x02

#define FS_CREATE_REGFILE               0x02
#define FILEOPEN_READ                   0x01
#define FILEOPEN_WRITE                  0x02

#define FS_READ_OP                      0x1
#define FS_WRITE_OP                     0x2

#define BDFS_FILE_READ                    0x01
#define BDFS_FILE_WRITE                   0x02
#define BDFS_FILE_ZERO_OFFSET_WRITE_OK    0x04


#include "bdfs_filter3_defs.h"
#include "scattergather.h"
#include "bdfs_bitmap.h"
#include "bdfs_object.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct SP_SpinLock {
   pthread_mutex_t mutex;
} SP_SpinLock;

#define SEMA_RANK_LEAF 1

extern BdfsObjectTable objectTable;
extern SP_SpinLock bdfsLock;

void *Bdfs_Alloc(int size);
void Bdfs_Free(void *ptr);
char *Bdfs_StrDup(const char *str);

#define Log(format, ...) printf(format, ## __VA_ARGS__); printf("\n");
#define Warning(format, ...) printf(format, ## __VA_ARGS__); printf("\n");


