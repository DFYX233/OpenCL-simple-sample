
#include <memory>
#include <iostream>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <CL/cl.h>
#include <windows.h> 

const int DATA_SIZE = 1024;

struct DispatchInfo {
	int globalID;
	int localID;
	int groupID;
};

template <typename T>
void print_info(std::string key, T value) {
	std::cout << std::setw(49) << std::left << key << value << std::endl;
}

cl_context CreateContextFromType(cl_device_type deviceType)
{
    cl_int errNum;
    cl_uint numPlatforms;
    cl_platform_id firstPlatformId;
    cl_context context = nullptr;

    //获取平台数量和信息
    errNum = clGetPlatformIDs(0, nullptr, &numPlatforms);
    if (errNum != CL_SUCCESS || numPlatforms <= 0)
    {
        std::cerr << "Failed to find any OpenCL platforms." << std::endl;
        return nullptr;
    }

    std::vector<cl_platform_id> platforms(numPlatforms);
    if (clGetPlatformIDs(numPlatforms, platforms.data(), nullptr) != CL_SUCCESS)
    { 
        return nullptr;
    }

	auto get_platform_info = [](cl_platform_id platform, cl_platform_info name)->std::string {
		size_t size_ret = 0;
		if (clGetPlatformInfo(platform, name, 0, NULL, &size_ret) != CL_SUCCESS) 
        { 
                return {}; 
        }
		std::string info;
		info.resize(size_ret);
		if (clGetPlatformInfo(platform, name, info.length(), (char*)info.data(), NULL) != CL_SUCCESS)
        {
            return {};
        }

		return info;
		};
	for (cl_platform_id platform : platforms) {
		print_info("  Platform Profile:", get_platform_info(platform, CL_PLATFORM_PROFILE));
		print_info("  Platform Version:", get_platform_info(platform, CL_PLATFORM_VERSION));
		print_info("  Platform Name:", get_platform_info(platform, CL_PLATFORM_NAME));
		print_info("  Platform Vendor:", get_platform_info(platform, CL_PLATFORM_VENDOR));
		print_info("  Platform Extensions:", get_platform_info(platform, CL_PLATFORM_EXTENSIONS));
	}

	//打印每个平台的设备信息
	for (cl_platform_id platform : platforms) {
		std::cout << std::endl << std::endl;
		print_info("  Platform Name:", get_platform_info(platform, CL_PLATFORM_NAME));

		//获取指定平台下的所有设备id
		cl_uint num_devices = 0;
		if (clGetDeviceIDs(platform, CL_DEVICE_TYPE_ALL, 0, NULL, &num_devices) != CL_SUCCESS) { return nullptr; }
		if (num_devices == 0) { return nullptr; }
		std::vector<cl_device_id> devices(num_devices);
		if (clGetDeviceIDs(platform, CL_DEVICE_TYPE_ALL, num_devices, devices.data(), NULL) != CL_SUCCESS) { return nullptr; }
		print_info("  Number of devices:", num_devices);

		//打印每个设备的信息
		for (cl_device_id device : devices) {
			std::string info;
			info.resize(256);
			if (clGetDeviceInfo(device, CL_DEVICE_NAME, sizeof(info), (char*)info.data(), NULL) == CL_SUCCESS) {
				print_info("  Device Name:", info);
			}

			if (clGetDeviceInfo(device, CL_DEVICE_VERSION, sizeof(info), (char*)info.data(), NULL) == CL_SUCCESS) {
				print_info("  Device Version:", info);
			}

			cl_device_type device_type;
			if (clGetDeviceInfo(device, CL_DEVICE_TYPE, sizeof(cl_device_type), &device_type, NULL) == CL_SUCCESS) {
				std::string value;
				if (device_type == CL_DEVICE_TYPE_DEFAULT) { value = "CL_DEVICE_TYPE_DEFAULT"; }
				else if (device_type == CL_DEVICE_TYPE_CPU) { value = "CL_DEVICE_TYPE_CPU"; }
				else if (device_type == CL_DEVICE_TYPE_GPU) { value = "CL_DEVICE_TYPE_GPU"; }
				else if (device_type == CL_DEVICE_TYPE_ACCELERATOR) { value = "CL_DEVICE_TYPE_ACCELERATOR"; }
				else if (device_type == CL_DEVICE_TYPE_CUSTOM) { value = "CL_DEVICE_TYPE_CUSTOM"; }
				print_info("  Device Type:", value);
			}
			cl_uint vendor_id;
			if (clGetDeviceInfo(device, CL_DEVICE_VENDOR_ID, sizeof(cl_uint), &vendor_id, NULL) == CL_SUCCESS) {
				print_info("  Vendor ID:", vendor_id);
			}
			cl_uint max_clock_frequency;
			if (clGetDeviceInfo(device, CL_DEVICE_MAX_CLOCK_FREQUENCY, sizeof(cl_uint), &max_clock_frequency, NULL) == CL_SUCCESS) {
				print_info("  Max Clock Frequency:", max_clock_frequency);
			}
			cl_uint max_compute_units;
			if (clGetDeviceInfo(device, CL_DEVICE_MAX_COMPUTE_UNITS, sizeof(cl_uint), &max_compute_units, NULL) == CL_SUCCESS) {
				print_info("  Max compute units:", max_compute_units);
			}
			cl_bool image_support;
            if (clGetDeviceInfo(device, CL_DEVICE_IMAGE_SUPPORT, sizeof(cl_bool), &image_support, NULL) == CL_SUCCESS) {
                print_info("  Image support:", image_support ? "Yes" : "No");
			}
			size_t image2d_max_width;
            if (clGetDeviceInfo(device, CL_DEVICE_IMAGE2D_MAX_WIDTH, sizeof(size_t), &image2d_max_width, NULL) == CL_SUCCESS) {
                print_info("  Max 2D image width:", image2d_max_width);
			}
            size_t image2d_max_height;
            if (clGetDeviceInfo(device, CL_DEVICE_IMAGE2D_MAX_HEIGHT, sizeof(size_t), &image2d_max_height, NULL) == CL_SUCCESS) {
                print_info("  Max 2D image height:", image2d_max_height);
			}
            size_t image3d_max_width;
            if (clGetDeviceInfo(device, CL_DEVICE_IMAGE3D_MAX_WIDTH, sizeof(size_t), &image3d_max_width, NULL) == CL_SUCCESS) {
				print_info("  Max 3D image width:", image3d_max_width);
                }
            size_t image3d_max_height;
			if (clGetDeviceInfo(device, CL_DEVICE_IMAGE3D_MAX_HEIGHT, sizeof(size_t), &image3d_max_height, NULL) == CL_SUCCESS) {
                print_info("  Max 3D image height:", image3d_max_height);
                }
			size_t image3d_max_depth;
            if (clGetDeviceInfo(device, CL_DEVICE_IMAGE3D_MAX_DEPTH, sizeof(size_t), &image3d_max_depth, NULL) == CL_SUCCESS) {
                print_info("  Max 3D image depth:", image3d_max_depth);
			}

			cl_uint max_work_item_dimensions;
			if (clGetDeviceInfo(device, CL_DEVICE_MAX_WORK_ITEM_DIMENSIONS, sizeof(cl_uint), &max_work_item_dimensions, NULL) == CL_SUCCESS) {
				print_info("  Max work items dimensions:", max_work_item_dimensions);
			}
			std::vector<size_t> max_work_item_sizes(max_work_item_dimensions);
			if (clGetDeviceInfo(device, CL_DEVICE_MAX_WORK_ITEM_SIZES, max_work_item_dimensions * sizeof(size_t), max_work_item_sizes.data(), NULL) == CL_SUCCESS) {
				std::string value = "[";
				for (size_t i = 0; i < max_work_item_dimensions; ++i) {
					if (i) { value += ", "; }
					value += std::to_string(max_work_item_sizes[i]);
				}
				value += "]";
				print_info("  Max work item sizes:", value);
			}
			size_t max_work_group_size;
			if (clGetDeviceInfo(device, CL_DEVICE_MAX_WORK_GROUP_SIZE, sizeof(size_t), &max_work_group_size, NULL) == CL_SUCCESS) {
				print_info("  Max work group size:", max_work_group_size);
			}


		}

	}

    // 选择一个OpenCL平台
	firstPlatformId = platforms[0];

    // Create context properties
    cl_context_properties contextProperties[] =
    {
        CL_CONTEXT_PLATFORM,
        (cl_context_properties)firstPlatformId,
        0
    };
    // Create the OpenCL context
    context = clCreateContextFromType(contextProperties, deviceType, nullptr, nullptr, &errNum);
    if (errNum != CL_SUCCESS)
    {
        std::cerr << "Failed to create OpenCL context." << std::endl;
        return nullptr;
    }
    return context;
}

cl_command_queue CreateCommandQueue(cl_context context, cl_device_id* device)
{
    cl_int errNum;
    cl_device_id* devices;
    cl_command_queue commandQueue = nullptr;
    size_t deviceBufferSize = -1;

	// 获取设备缓冲区大小

    errNum = clGetContextInfo(context, CL_CONTEXT_DEVICES, 0, nullptr, &deviceBufferSize);

    if (errNum != CL_SUCCESS)
    {
        std::cerr << "Failed to get context info." << std::endl;
        return nullptr;
    }
    if (deviceBufferSize <= 0)
    {
        std::cerr << "No devices available." << std::endl;
        return nullptr;
    }
    // Allocate memory for the devices buffer
    devices = new cl_device_id[deviceBufferSize / sizeof(cl_device_id)];
    // Get the devices
    errNum = clGetContextInfo(context, CL_CONTEXT_DEVICES, deviceBufferSize, devices, nullptr);
    if (errNum != CL_SUCCESS)
    {
        delete[] devices;
        std::cerr << "Failed to get device IDs." << std::endl;
        return nullptr;
    }

    // Create a command queue for the first device
    commandQueue = clCreateCommandQueueWithProperties(context, devices[0], 0, nullptr);
    if (commandQueue == nullptr)
    {
        delete[] devices;
        std::cerr << "Failed to create command queue." << std::endl;
        return nullptr;
    }
    *device = devices[0];
    delete[] devices;
    return commandQueue;
}

cl_program CreateProgram(cl_context context, cl_device_id device, const char* fileName)
{
    cl_int errNum;
    cl_program program;
    std::ifstream kernelFile(fileName, std::ios::in);
    if (!kernelFile.is_open())
    {
        std::cerr << "Failed to open kernel file: " << fileName << std::endl;
        return nullptr;
    }
    std::ostringstream oss;
    oss << kernelFile.rdbuf();
    std::string srcStdStr = oss.str();
    const char* srcStr = srcStdStr.c_str();
    // Create the program
    program = clCreateProgramWithSource(context, 1, (const char**)&srcStr, nullptr, &errNum);
    if (errNum != CL_SUCCESS)
    {
        std::cerr << "Failed to create CL program from source." << std::endl;
        return nullptr;
    }
    // Build the program
    errNum = clBuildProgram(program, 0, nullptr, nullptr, nullptr, nullptr);
    if (errNum != CL_SUCCESS)
    {
        char buildLog[16384];
        clGetProgramBuildInfo(program, device, CL_PROGRAM_BUILD_LOG, sizeof(buildLog), buildLog, nullptr);
        std::cerr << "Error in kernel: " << std::endl;
        std::cerr << buildLog << std::endl;
        clReleaseProgram(program);
        return nullptr;
    }
    return program;
}

bool CreateMemObject(cl_context context,cl_mem* memObj, size_t size, cl_mem_flags flags, void* hostPtr = nullptr)
{
    cl_int errNum;
    *memObj = clCreateBuffer(context, flags | (hostPtr ? CL_MEM_COPY_HOST_PTR : 0), size, hostPtr, &errNum);
    if (errNum != CL_SUCCESS)
    {
        std::cerr << "Failed to create memory object." << std::endl;
        return false;
    }
    return true;
}

void CleaupMemObject(cl_mem memObj)
{
    clReleaseMemObject(memObj);
}

int main()
{

	const char* title = "OpenCL Sample";
	SetConsoleTitleA(title);

    cl_context context = nullptr;
	cl_command_queue commandQueue = nullptr;
	cl_program program = nullptr;
    cl_device_id device = nullptr;
	cl_kernel kernel = nullptr;
    cl_int errrNum;

    context = CreateContextFromType(CL_DEVICE_TYPE_GPU);
    commandQueue = CreateCommandQueue(context, &device);
    program = CreateProgram(context, device, "kernel.cl");
    if (program == nullptr)
    {
        clReleaseCommandQueue(commandQueue);
        clReleaseContext(context);
        return 1;
    }


    //准备数据
	float inputA[DATA_SIZE];
	float inputB[DATA_SIZE];
	float output[DATA_SIZE];
	DispatchInfo dispatchInfo[DATA_SIZE];

    for (int i = 0; i < DATA_SIZE; i++)
    {
        inputA[i] = static_cast<float>(i);
        inputB[i] = static_cast<float>(DATA_SIZE - i);
        output[i] = 0.0f;
    }

	cl_mem inputAMem = nullptr;
	cl_mem inputBMem = nullptr;
	cl_mem outputMem = nullptr;
	cl_mem DispatchInfoMem = nullptr;
	CreateMemObject(context, &inputAMem, sizeof(float) * DATA_SIZE, CL_MEM_READ_ONLY, inputA);
	CreateMemObject(context, &inputBMem, sizeof(float) * DATA_SIZE, CL_MEM_READ_ONLY, inputB);
	CreateMemObject(context, &outputMem, sizeof(float) * DATA_SIZE, CL_MEM_WRITE_ONLY, nullptr);
	CreateMemObject(context, &DispatchInfoMem, sizeof(DispatchInfo) * DATA_SIZE, CL_MEM_WRITE_ONLY, nullptr);

    kernel = clCreateKernel(program, "vector_add", nullptr);

	errrNum = clSetKernelArg(kernel, 0, sizeof(cl_mem), &inputAMem);
	errrNum |= clSetKernelArg(kernel, 1, sizeof(cl_mem), &inputBMem);
	errrNum |= clSetKernelArg(kernel, 2, sizeof(cl_mem), &outputMem);
	errrNum |= clSetKernelArg(kernel, 3, sizeof(cl_int), &DATA_SIZE);
	errrNum |= clSetKernelArg(kernel, 4, sizeof(cl_mem), &DispatchInfoMem);

	//定义工作项 索引空间
	size_t globalWorkSize[3] = { DATA_SIZE,1,1 };
	size_t localWorkSize[3] = { 64,1,1 };

	//执行内核
	errrNum = clEnqueueNDRangeKernel(commandQueue, kernel, 1, nullptr, globalWorkSize, localWorkSize, 0, nullptr, nullptr);

    //回读
	errrNum = clEnqueueReadBuffer(commandQueue, outputMem, CL_TRUE, 0, sizeof(float) * DATA_SIZE, output, 0, nullptr, nullptr);
	errrNum = clEnqueueReadBuffer(commandQueue, DispatchInfoMem, CL_TRUE, 0, sizeof(DispatchInfo) * DATA_SIZE, dispatchInfo, 0, nullptr, nullptr);

	// 输出结果
    for (int i = 0; i < DATA_SIZE; i++)
    {
		std::cout << inputA[i] << " + " << inputB[i] << " = " << output[i] << " globalID:" << dispatchInfo[i].globalID << " localID:" << dispatchInfo[i].localID << " groupID:" << dispatchInfo[i].groupID << std::endl;
    }

	

    //Clean up
	CleaupMemObject(inputAMem);
	CleaupMemObject(inputBMem);
	CleaupMemObject(outputMem);

	clReleaseKernel(kernel);
    clReleaseProgram(program);
    clReleaseCommandQueue(commandQueue);
    clReleaseContext(context);

    getchar();
	return 0;
}

