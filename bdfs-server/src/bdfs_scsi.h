#ifndef _BDFS_SCSI_H_
#define _BDFS_SCSI_H_

#ifdef __cplusplus
extern "C" {
#endif
int SCSIIssueCommand(struct sg_io_hdr *p_hdr, const char *tag);
struct sg_io_hdr *SCSIInit(const char *devName);
#ifdef __cplusplus
}
#endif

#endif
