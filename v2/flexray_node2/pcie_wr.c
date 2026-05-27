#include "pcie_wr.h"
#include <unistd.h>
#include <stdio.h>

void PCIEWrite(int fd,unsigned int Address,unsigned int Data)//向地址为Address的存储单元存写入数据Data
{
	struct pcie_rw_request req;
	int ret;
	req.offset = Address;
	req.value = Data;
	ret = write(fd, &req, sizeof(req));
	if (ret == sizeof(req)) {
			// printf("Write to offset 0x%08x: 0x%08x\n", req.offset, req.value);
	} else {
			perror("Write failed\n");
	}
}
void PCIERead(int fd,unsigned int *Store,unsigned int Address)//把地址为Address的数据存贮在指针Store指向的地址
{
	struct pcie_rw_request req;
	int ret;
	req.offset = Address;
	ret = read(fd, &req, sizeof(req));
	if (ret == sizeof(req)) {
			// printf("Read from offset 0x%08x: 0x%08x\n", req.offset, req.value);
	} else {
			perror("Read failed\n");
	}
	*Store = req.value;
}