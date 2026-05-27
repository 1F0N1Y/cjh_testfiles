
struct pcie_rw_request {
        unsigned int offset;
        unsigned int value;
        int is_write;   // 0:read 1:write
};

void PCIERead(int fd,unsigned int *Store,unsigned int Address);
void PCIEWrite(int fd,unsigned int Address,unsigned int Data);