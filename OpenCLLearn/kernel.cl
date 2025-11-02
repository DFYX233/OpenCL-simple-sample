struct DispatchInfo{
	int globalID;
	int localID;
	int groupID;
};

__kernel void vector_add(__global const float* A,
			__global const float* B,
			__global float* C,
			const int N,
			__global struct DispatchInfo* Info)
{
	int id = get_global_id(0);
	if (id < N) {
		C[id] = A[id] + B[id];

		Info[id].globalID = get_global_id(0);
		Info[id].localID = get_local_id(0);
		Info[id].groupID = get_group_id(0);
	}
}
