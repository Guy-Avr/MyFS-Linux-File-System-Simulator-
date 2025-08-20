#include "myfs.h"
#include <string.h>
#include <iostream>
#include <math.h>
#include <sstream>

const char *MyFs::MYFS_MAGIC = "MYFS";

MyFs::MyFs(BlockDeviceSimulator *blkdevsim_):blkdevsim(blkdevsim_) {
	myfs_header header;
	blkdevsim->read(0, sizeof(header), (char *)&header);

	if (strncmp(header.magic, MYFS_MAGIC, sizeof(header.magic)) != 0 ||
	    (header.version != CURR_VERSION)) {
		std::cout << "Did not find myfs instance on blkdev" << std::endl;
		std::cout << "Creating..." << std::endl;
		format();
		std::cout << "Finished!" << std::endl;
	}
}

void MyFs::format() {
	// put the header in place
	myfs_header header;
	strncpy(header.magic, MYFS_MAGIC, sizeof(header.magic));
	header.version = CURR_VERSION;
	blkdevsim->write(0, sizeof(header), (const char*)&header);

	// TODO: put your format code here
	memset(inodes, 0, sizeof(inodes));

	blkdevsim->write(INODE_BLOCK * BLOCK_SIZE, sizeof(inodes), (const char*)inodes);

	char empty_block[BLOCK_SIZE] = {0};
	for (int i = FIRST_DATA_BLOCK; i < 100; ++i) {
		blkdevsim->write(i * BLOCK_SIZE, BLOCK_SIZE, empty_block);
	}

}

void MyFs::create_file(std::string path_str, bool directory) {
	load_inodes();

	for (int i = 0; i < MAX_INODES; ++i) {
		if (inodes[i].used && path_str == inodes[i].name) {
			throw std::runtime_error("file already exists");
		}
	}

	int idx = -1;
	for (int i = 0; i < MAX_INODES; ++i) {
		if (!inodes[i].used) {
			idx = i;
			break;
		}
	}
	if (idx == -1) throw std::runtime_error("no space for more files");

	inodes[idx].used = true;

	std::string trimmed_name = path_str;
	if (trimmed_name.length() >= sizeof(inodes[idx].name)) {
		trimmed_name = trimmed_name.substr(0, sizeof(inodes[idx].name) - 1);
	}
	strncpy(inodes[idx].name, trimmed_name.c_str(), sizeof(inodes[idx].name));
	inodes[idx].name[sizeof(inodes[idx].name) - 1] = '\0';
	inodes[idx].is_directory = directory;
	inodes[idx].size = 0;
	inodes[idx].block_index = FIRST_DATA_BLOCK + idx;

	save_inodes();
}

std::string MyFs::get_content(std::string path_str) {
	load_inodes();

	for (int i = 0; i < MAX_INODES; ++i) {
		if (inodes[i].used && path_str == inodes[i].name) {
			if (inodes[i].size == 0) {
				return std::string();
			}

			char *buf = new char[inodes[i].size];
			blkdevsim->read(inodes[i].block_index * BLOCK_SIZE, inodes[i].size, buf);

			std::string content(buf, inodes[i].size);

			delete[] buf;
			return content;
		}
	}

	throw std::runtime_error("file not found");
}

void MyFs::set_content(std::string path_str, std::string content) {
	load_inodes();

	for (int i = 0; i < MAX_INODES; ++i) {
		if (inodes[i].used && path_str == inodes[i].name) {

			if (content.empty() || content.back() != '\0') {
				content.push_back('\0');
			}

			char empty_block[BLOCK_SIZE] = {0};
			blkdevsim->write(inodes[i].block_index * BLOCK_SIZE, content.size(), content.c_str());

			blkdevsim->write(inodes[i].block_index * BLOCK_SIZE, content.size(), content.c_str());


			inodes[i].size = content.size();
			save_inodes();
			return;
		}
	}

	throw std::runtime_error("file not found");
}

void MyFs::list_dir(std::string path_str) {
	load_inodes();

	for (int i = 0; i < MAX_INODES; ++i) {
		if (inodes[i].used) {
			std::cout << inodes[i].name << "\t\t" << inodes[i].size << std::endl;
		}
	}
}

void MyFs::remove_file(std::string path_str) {
	load_inodes();

	for (int i = 0; i < MAX_INODES; ++i) {
		if (inodes[i].used && path_str == inodes[i].name) {
			inodes[i].used = false;
			inodes[i].size = 0;

			char empty[BLOCK_SIZE] = {0};
			blkdevsim->write(inodes[i].block_index, BLOCK_SIZE, empty);

			save_inodes();
			return;
		}
	}

	throw std::runtime_error("file not found");
}