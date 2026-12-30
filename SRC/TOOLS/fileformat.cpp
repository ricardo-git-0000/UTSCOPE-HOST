// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

#include <io.h>
#include <cstring>
#include <fstream>
#include <iostream>

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

#include "fileformat.h"
#include "common_error_code.h"
#include "log.h"                                
#include "ctimer.h"
#include "utils.h"

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int FS_DirectoryExists(char* path, char* full_path, bool create)
{
   char str_error[255];
   LPVOID lpMsgBuf;
   DWORD error;
   int i, result = ECOM_NONE;
   vector<string> directories;
   string full_path_string;
   size_t position = 0, currentPosition = 0;
   struct stat buffer;
   string path_buffer;
   char drive[_MAX_DRIVE];
   char dir[_MAX_DIR];
   char fname[_MAX_FNAME];
   char ext[_MAX_EXT];

   if (path[0] == 0) path = "./";
   if (GetFullPathName(path, 255, full_path, NULL) == 0)
   {
      if ((error = GetLastError()) != 0)
      {
         FormatMessage(
            FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
            NULL,
            error,
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
            (LPTSTR)&lpMsgBuf,
            0,
            NULL);
         sprintf(str_error, "(Win32 Error Code: %d) %s", error, (char*)lpMsgBuf);
         return ELOG(str_error, ECOM_PathFile);
      }
      strcpy(full_path, path);
   }

   _splitpath(full_path, drive, dir, fname, ext);
   full_path_string.insert(0, dir, strlen(dir));

   if (!stat(full_path, &buffer) == 0)
   {
      if (create)
      {
         while (currentPosition != -1)
         {
            currentPosition = full_path_string.find_first_of('\\', position);
            path_buffer = full_path_string.substr(position, currentPosition - position);
            if (path_buffer.length() > 0) directories.push_back(path_buffer);
            position = currentPosition + 1;
         }
         path_buffer.insert(0, drive, strlen(drive));
         path_buffer.insert(path_buffer.length(), "\\", strlen("\\"));
         if (directories.size() > 0)
         {
            for (i = 0; i < directories.size(); i++)
            {
               path_buffer.insert(path_buffer.length(), directories[i]);
               path_buffer.insert(path_buffer.length(), "\\", strlen("\\"));
               CreateDirectory(&path_buffer[0], NULL);
            }
         }
         if (strlen(fname) > 0)
         {
            path_buffer.insert(path_buffer.length(), fname, strlen(fname));
            path_buffer.insert(path_buffer.length(), "\\", strlen("\\"));
            CreateDirectory(&path_buffer[0], NULL);
         }
      }
      else
      {
         sprintf(str_error, "'%s' directory doesn't exist", full_path);
         result = ELOG(str_error, ECOM_PathFile);
      }
   }
   result = stat(full_path, &buffer) == 0 ? 1 : 0;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool FS_FileReadWriteAccess(char *file_name)  
{  
bool result = false;

   // Check for existence.  
   if (_access(file_name, 0 ) == 0)
   {  
      // Check for read-write permission.  
      if (_access(file_name, 6) == 0)  result = true;
   }
   return result;
} 
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool FS_FileReadAccess(char *file_name)  
{  
bool result = false;

   // Check for existence.  
   if (_access(file_name, 0 ) == 0)
   {  
      // Check for read-write permission.  
      if (_access(file_name, 4) == 0)  result = true;
   }
   return result;
} 
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool FS_FileWriteAccess(char *file_name)  
{  
bool result = false;

   // Check for existence.  
   if (_access(file_name, 0 ) == 0)
   {  
      // Check for read-write permission.  
      if (_access(file_name, 2) == 0)  result = true;
   }
   return result;
} 
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool FS_FileAccess(char *file_name)  
{  
bool result = false;

   // Check for existence.  
   if (_access(file_name, 0 ) == 0)
   {  
      // Check for read-write permission.  
      if (_access(file_name, 6) == 0)  result = true;
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool FS_FileExists(char* file_name)
{
   return (_access(file_name, 0) >= 0);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
bool FS_FileExists(AnsiString file_name)
{
   return (_access(file_name.c_str(), 0) >= 0);
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
AnsiString FS_ChangeFileExtension(AnsiString file_path, AnsiString extension)
{
   int i, idx_dot;
   AnsiString result = "";
   bool flag;

   for (flag = false, i = StrLength(file_path) - 1; i > 0 && !flag; i--)
   {
      if (file_path[i] == '.') { flag = true; i++; }
      else if (file_path[i] == '\\') i = 0;
   }
   idx_dot = i;
   if (idx_dot > 0)
   {
      for (i = 0; i < idx_dot && i < StrLength(file_path); i++) result.insert(StrLength(result), 1, file_path[i]);
      result += extension;
   }
   else result = file_path + extension;
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long long FS_Write (TFileStream ^f, char *data, unsigned long long n_data)
{
unsigned long long n_written_bytes = 0;
AnsiString str;
cli::array<System::Byte> ^buffer_data = nullptr;
pin_ptr<byte> ptr_buffer_data;

   if (f != nullptr && data != NULL)
   {

      buffer_data = gcnew cli::array<System::Byte>(n_data+100);
      ptr_buffer_data = &buffer_data[0];
      memcpy(ptr_buffer_data, data, n_data);
      try
      {
         f->Flush();
         f->Write(buffer_data, 0, (System::Int32)n_data);
         f->Flush();
      }
      catch (...)
      {
         NEELOG();
         if (buffer_data != nullptr) delete buffer_data;
         throw;
      }
      if (buffer_data != nullptr) delete buffer_data;
      n_written_bytes = n_data;
   }
   return n_written_bytes;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long long FS_Write(FILE *f, char* data, unsigned long long n_data)
{
    unsigned long long i, block = 0, n_data_wr, size_block = 1024 * 1024 * 1024;
    for (i = 0; i < n_data; i += block)
    {
        if (n_data - i < size_block) block = n_data - i;
        else block = size_block;
        n_data_wr = fwrite(data, 1, block, f);
    }

    n_data = fwrite(data, 1, n_data, f);
    return n_data;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 FS_Write(fstream& f, const char* data, uint64 n_data) 
{
    uint64_t i = 0, block = 0, result = 0;
    try 
    {
        f.exceptions(std::ofstream::badbit | std::ofstream::failbit); // no incluir eofbit innecesariamente
        while (i < n_data) 
        {
            uint64_t remaining = n_data - i;
            block = (remaining < FILE_SIZE_BLOCK) ? remaining : FILE_SIZE_BLOCK;
            if (data == nullptr) throw std::runtime_error("null buffer");
            // asegurar conversión a streamsize
            if (block > static_cast<uint64_t>(std::numeric_limits<std::streamsize>::max()))
                throw std::overflow_error("block too large for streamsize");
            f.write(data + i, static_cast<std::streamsize>(block));
            if (!f.good()) throw std::runtime_error("stream not good after write");
            i += block;
        }
        result = i;
    }
    catch (const std::exception& e) {
        ELOG((char*)e.what(), ECOM_PathFile);
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
//uint64 FS_Write(fstream &f, char* data, uint64 n_data)
//{
//    uint64 i, block = 0, result = 0;
//    bool flag_error;
// 
//    try
//    {
//        f.exceptions(std::ofstream::badbit | std::ofstream::failbit | std::ofstream::eofbit);
//        for (i = 0, flag_error = false; !flag_error && i < n_data; i += block, data += block)
//        {
//            if (n_data - i < (unsigned long long)FILE_SIZE_BLOCK) block = n_data - i;
//            else block = (unsigned long long)FILE_SIZE_BLOCK;
//            f.write(data, block);
//            if (!f.good())
//            {
//                flag_error = true;
//                if (f.eof()) { ELOG("End-of-File reached on input operation", ECOM_PathFile); }
//                if (f.fail()) { ELOG("Logical error on I/O operation", ECOM_PathFile); }
//                if (f.bad()) { ELOG("Read/writing error on I/O operation", ECOM_PathFile); }
//            }
//        }
//        result = i;
//    }
//    catch (std::ofstream::failure& e)
//    {
//        ELOG((char*)e.what(), ECOM_PathFile);
//    }
//    return result;
//}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long long FS_Read (TFileStream ^f, char *data, unsigned long long n_data)
{
unsigned long long n_read_bytes = 0;
cli::array<System::Byte> ^buffer_data = gcnew cli::array<System::Byte>(n_data);
pin_ptr<byte> ptr_buffer_data = &buffer_data[0];

   if (f != nullptr && data != NULL && buffer_data != nullptr)
   {
      try
      {
         n_read_bytes = (unsigned long)f->Read(buffer_data, 0, (System::Int32)n_data);
      }
      catch (...)
      {
         NEELOG();
         throw;
      }
      memcpy(data, ptr_buffer_data, n_read_bytes);
   }
   return n_read_bytes;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
unsigned long long FS_Read(fstream& f, char* data, unsigned long long n_data)
{
    unsigned long long i, block = 0, result = 0;
    bool flag_error;

    try
    {
        f.exceptions(std::ofstream::badbit | std::ofstream::failbit | std::ofstream::eofbit);
        for (i = 0, flag_error = false; !flag_error && i < n_data; i += block, data += block)
        {
            if (n_data - i < (unsigned long long)FILE_SIZE_BLOCK) block = n_data - i;
            else block = (unsigned long long)FILE_SIZE_BLOCK;
            f.read(data, block);
            if (!f.good())
            {
                flag_error = true;
                if (f.eof()) { ELOG("End-of-File reached on input operation", ECOM_PathFile); }
                if (f.fail()) { ELOG("Logical error on I/O operation", ECOM_PathFile); }
                if (f.bad()) { ELOG("Read/writing error on I/O operation", ECOM_PathFile); }
            }
        }
        result = i;
    }
    catch (std::ofstream::failure& e)
    {
        ELOG((char*)e.what(), ECOM_PathFile);
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 FS_Seek (TFileStream ^f, int64 offset, T_FS_SeekOrigin origin)
{
int64 result = 0;
System::IO::SeekOrigin file_origin;

   if (f != nullptr)
   {
      switch(origin)
      {
      case FS_SeekBegin:
         if (f->Position == offset) return f->Position;
         file_origin = System::IO::SeekOrigin::Begin;
         break;
      case FS_SeekCurrent: file_origin = System::IO::SeekOrigin::Current; break;
      case FS_SeekEnd: file_origin = System::IO::SeekOrigin::End; break;
      default: return result; break;
      }

      try
      {
         result = f->Seek(offset, file_origin);
      }
      catch (...)
      {
         NEELOG();
         throw;
      }
   }
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 FS_Seek(fstream &f, int64 offset, T_FS_SeekOrigin origin)
{
    int64 result = 0;
    ios_base::seekdir file_origin;

    if (!f.is_open()) return 0;
    switch (origin)
    {
    case FS_SeekBegin:
        if (f.tellp() == offset) return f.tellp();
        file_origin = ios_base::beg;
        break;
    case FS_SeekCurrent: file_origin = ios_base::cur; break;
    case FS_SeekEnd: file_origin = ios_base::end; break;
    default: return result; break;
    }

    try
    {
        f.seekp(offset, file_origin);
        result = f.tellp();
    }
    catch (...)
    {
        NEELOG();
        throw;
    }
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 FS_Size (TFileStream ^f)
{
   if (f != nullptr) return f->Length;
   else return 0;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int64 FS_Size(fstream &f)
{
    int64 bak_position, result = 0;

    if (!f.is_open()) return 0;
    bak_position = f.tellg();
    f.seekg(0, ios_base::end);
    result = f.tellg();
    f.seekg(bak_position);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
AnsiString FS_GetPathFileName(AnsiString path)
{
   AnsiString result = path;
   size_t i = path.rfind("\\", path.length());
   i++;
   if (i != string::npos)
      result = path.substr(i, path.length() - i);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void FS_Flush (TFileStream ^f)
{
   if (f != nullptr) f->Flush();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void FS_Flush(fstream &f)
{
    if (!f.is_open()) return;
    f.flush();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 FS_RDPosition(fstream& f)
{
    uint64 result = 0;

    if (f.is_open()) result = f.tellg();
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
uint64 FS_WRPosition(fstream& f)
{
    uint64 result = 0;

    if (f.is_open()) result = f.tellp();
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void FS_Close(TFileStream^ f)
{
   if (f != nullptr) f->Close();
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
void FS_Close(fstream &f)
{
    if (!f.is_open()) return;
    try
    {
        f.exceptions(std::ofstream::badbit | std::ofstream::failbit | std::ofstream::eofbit);
        f.close();
    }
    catch (std::ofstream::failure& e)
    {
        ELOG((char*)e.what(), ECOM_PathFile);
    }
}


// _____________________________________________________________________________
// ------ FILE Type Write Access
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, char *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char, 1, 1, f);

	fwrite((unsigned long *)&data_size, sizeof(unsigned long), 1, f);
	fwrite((unsigned long *)&n_data, sizeof(unsigned long), 1, f);
   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      fwrite((char*)data,data_size, n_data, f);
   }

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, vector<unsigned char> &data)
{
char data_char;
unsigned long data_size = sizeof(unsigned char);
unsigned long n_data = (unsigned long)data.size();

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long *)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long *)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((unsigned char *)&data[0],data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char *)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, unsigned char data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long *)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long *)&n_data,sizeof(unsigned long),1,f);
	fwrite((unsigned char *)&data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, AnsiString data)
{
char data_char;
unsigned long data_size = 1;
unsigned long n_data = (unsigned long)data.length() + 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   fwrite((char *)&data_char,1,1,f);

	fwrite((unsigned long *)&data_size, sizeof(unsigned long), 1, f);
	fwrite((unsigned long *)&n_data, sizeof(unsigned long), 1, f);
   if (n_data > 0) fwrite((char *)data.c_str(), 1, n_data, f);

	data_char = APPBIN_fCAMPO;
   fwrite((char *)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, float *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) n_data = 0;

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((float*)data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, vector<float> &data)
{
char data_char;
unsigned long data_size = sizeof(float);
unsigned long n_data = (unsigned long)data.size();

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((float *)&data[0],data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, float data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
	fwrite((float*)&data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, double *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) n_data = 0;

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((double*)data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, double data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
	fwrite((double*)&data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, short int *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) n_data = 0;

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((short int*)data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, vector<short int> &data)
{
char data_char;
unsigned long data_size = sizeof(short int);
unsigned long n_data = (unsigned long)data.size();

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
	if (n_data > 0) fwrite((short int*)&data[0],data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, unsigned short *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) n_data = 0;

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((unsigned short*)data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, vector<unsigned short> &data)
{
char data_char;
unsigned long data_size = sizeof(unsigned short);
unsigned long n_data = (unsigned long)data.size();

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long *)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long *)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((unsigned short *)&data[0],data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char *)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, unsigned short data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long *)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long *)&n_data,sizeof(unsigned long),1,f);
	fwrite((unsigned short *)&data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, int *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) n_data = 0;

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((int*)data,data_size,n_data,f);

	data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, vector<int> &data)
{
char data_char;
unsigned long data_size = sizeof(int);
unsigned long n_data = (unsigned long)data.size();

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long *)&data_size, sizeof(unsigned long), 1, f);
	fwrite((unsigned long *)&n_data, sizeof(unsigned long), 1, f);
   if (n_data > 0) fwrite((int *)&data[0], data_size, n_data, f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, int data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
	fwrite((int*)&data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, bool data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
	fwrite((bool *)&data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, unsigned long *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) n_data = 0;

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((unsigned long*)data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, unsigned long data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
	return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, long *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));

	if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) n_data = 0;

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long*)&data_size,sizeof(unsigned long),1,f);
	fwrite((unsigned long*)&n_data,sizeof(unsigned long),1,f);
   if (n_data > 0) fwrite((long*)data,data_size,n_data,f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (FILE *f, unsigned long long data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
	fwrite((char*)&data_char,1,1,f);

	fwrite((unsigned long *)&data_size, sizeof(unsigned long), 1, f);
	fwrite((unsigned long *)&n_data, sizeof(unsigned long), 1, f);
	fwrite((unsigned long long *)&data, data_size, n_data, f);

   data_char = APPBIN_fCAMPO;
	fwrite((char*)&data_char,1,1,f);
	return ECOM_NONE;
}


// _____________________________________________________________________________
// ------ FILE Type Read Access
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, char *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(*data);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((char *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, AnsiString *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > 255) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      data->resize(n_data_file);
      if (data->length() < n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
      if (fread((char *)data->c_str(), data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, float *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(*data);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((float *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, vector<float> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(float);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      if (fread((float *)&data[0], data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }
   else data.clear();

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, unsigned char *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(*data);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((unsigned char *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, vector<unsigned char> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(unsigned char);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      if (fread((unsigned char *)&data[0], data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }
   else data.clear();

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, unsigned char *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((unsigned char *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, float *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((float *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, double *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(*data);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((double *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, double *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((double *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, short int *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(*data);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((short int *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, short int *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((short int *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, vector<short int> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(short int);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      if (fread((short int *)&data[0], data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }
   else data.clear();

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, unsigned short *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(*data);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((unsigned short *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, vector<unsigned short> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(unsigned short);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      if (fread((unsigned short *)&data[0], data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }
   else data.clear();

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, unsigned short *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((unsigned short *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, int *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(*data);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((int *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, vector<int> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(int);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      if (fread((int *)&data[0], data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }
   else data.clear();

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, int *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size)
      return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((int *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, unsigned int *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((unsigned int *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, bool *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((bool *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, unsigned long *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(*data);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((unsigned long *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, unsigned long *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((unsigned long *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, unsigned long long *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((unsigned long long *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, long *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(*data);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((long *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, long *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((long *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, int64 *data)
{
char data_char;
unsigned long data_size_file, data_size = sizeof(*data);
unsigned long n_data_file, n_data = 1;

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      if (fread((int64 *)data, data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (FILE *f, vector<int64> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(int64);

   if (f == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&data_size_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (fread((unsigned long *)&n_data_file,sizeof(unsigned long),1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      if (fread((int64 *)&data[0], data_size, n_data_file, f) != n_data_file) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }
   else data.clear();

   if (fread((char *)&data_char,1,1,f) != 1) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return n_data_file;
}

// _____________________________________________________________________________
// ------ TFileStream Type Open Access
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
TFileStream ^OpenFileStream (char *file, T_FS_OpenMode mode)
{
bool retry;
TFileStream ^result = nullptr;
System::String ^file_name = nullptr;
CTimeout *timeout = NULL;
System::IO::FileMode file_mode;
System::IO::FileAccess file_access;
   
   switch (mode)
   {
   case FS_OpenRead: 
      if (!FS_FileReadAccess(file)) return nullptr;
      file_mode = System::IO::FileMode::Open;
      file_access = System::IO::FileAccess::Read;  
      break;
   case FS_OpenReadWrite: 
      if (!FS_FileReadWriteAccess(file)) return nullptr;
      file_mode = System::IO::FileMode::Open;
      file_access = System::IO::FileAccess::ReadWrite;  
      break;
   case FS_Create: 
      file_mode = System::IO::FileMode::Create;  
      file_access = System::IO::FileAccess::ReadWrite;  
      break;
   default: return result; break;
   }

   file_name = gcnew System::String(file);
   if ((timeout = new CTimeout(300., MILISECONDS)) == NULL) return result;

   timeout->Start();
   do
   {
      retry = false;
      try
      {
         if ((result = gcnew TFileStream(file_name, file_mode)) == nullptr)
         {
            if (timeout != NULL) delete timeout;
            timeout = NULL;
            if (timeout != nullptr) delete file_name; 
            file_name = nullptr;
            return result;
         }
      }
      catch (...)
      {
         if (timeout != NULL) delete timeout;
         timeout = NULL;
         if (timeout != nullptr) delete file_name; 
         file_name = nullptr;
         result = nullptr;
      }
   }
   while (retry && !timeout->Timeout());
   if (timeout != NULL) delete timeout;
   if (file_name != nullptr) delete file_name;
   return result;
}

// _____________________________________________________________________________
// ------ TFileStream Type Write Access
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, char *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      n_bytes = sizeof((*data)) * n_data;
      if (FS_Write(f,(char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, AnsiString data)
{
char data_char;
unsigned long data_size = 1;
unsigned long n_bytes;
unsigned long n_data;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   n_data = (unsigned long)data.length() + 1;

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = n_data;
      if (FS_Write(f,(char*)data.c_str(), n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, float *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      n_bytes = sizeof((*data)) * n_data;
      if (FS_Write(f,(char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, vector<float> &data)
{
char data_char;
unsigned long data_size = sizeof(float);
unsigned long n_data = (unsigned long)data.size();
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(float) * n_data;
      if (FS_Write(f,(char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, unsigned char *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      n_bytes = sizeof((*data)) * n_data;
      if (FS_Write(f,(char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, unsigned char data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, float data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, double *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      n_bytes = sizeof((*data)) * n_data;
      if (FS_Write(f,(char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, double data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, short int *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      n_bytes = sizeof((*data)) * n_data;
      if (FS_Write(f,(char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(TFileStream^ f, short int* data, unsigned long long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    unsigned long long n_bytes;

    if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, vector<short int> &data)
{
char data_char;
unsigned long data_size = sizeof(short int);
unsigned long n_data = (unsigned long)data.size();
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(short int) * n_data;
      if (FS_Write(f,(char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(TFileStream^ f, vector<double>& data)
{
   char data_char;
   unsigned long data_size = sizeof(double);
   unsigned long n_data = (unsigned long)data.size();
   unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

   data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = data_size * n_data;
      if (FS_Write(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
   }

   data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, short int data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, unsigned short *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      n_bytes = sizeof((*data)) * n_data;
      if (FS_Write(f,(char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(TFileStream^ f, unsigned short* data, unsigned long long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    unsigned long n_bytes;

    if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, vector<unsigned short> &data)
{
char data_char;
unsigned long data_size = sizeof(unsigned short);
unsigned long n_data = (unsigned long)data.size();
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = data_size * n_data;
      if (FS_Write(f,(char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, unsigned short data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, int *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      n_bytes = sizeof((*data)) * n_data;
      if (FS_Write(f,(char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, vector<int> &data)
{
char data_char;
unsigned long data_size = sizeof(int);
unsigned long n_data = (unsigned long)data.size();
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = data_size * n_data;
      if (FS_Write(f,(char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, int data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, unsigned int data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, bool data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, unsigned long *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      n_bytes = sizeof((*data)) * n_data;
      if (FS_Write(f,(char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, unsigned long data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, long *data, unsigned long n_data)
{
char data_char;
unsigned long data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
      n_bytes = sizeof((*data)) * n_data;
      if (FS_Write(f,(char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, long data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, int64 data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, vector<int64> &data)
{
char data_char;
unsigned long data_size = sizeof(int64);
unsigned long n_data = (unsigned long)data.size();
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(int64) * n_data;
      if (FS_Write(f,(char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField (TFileStream ^f, uint64 data)
{
char data_char;
unsigned long data_size = sizeof(data);
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

	data_char = APPBIN_iCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size);
   if (FS_Write(f,(char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data);
   if (FS_Write(f,(char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data > 0)
   {
      n_bytes = sizeof(data) * n_data;
      if (FS_Write(f,(char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

	data_char = APPBIN_fCAMPO;
   n_bytes = sizeof(data_char);
   if (FS_Write(f,(char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}


// _____________________________________________________________________________
// ------ TFileStream Type Read Access
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, char *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_bytes;
int result = ECOM_NONE;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data)
      return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = result = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, AnsiString *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = data_size * n_data_file;
      data->resize(n_bytes);
      if (data->length() < n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
      if (FS_Read(f, (char*)data->c_str(), n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, float *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, vector<float> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(float);
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      n_bytes = sizeof(float) * n_data_file;
      if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(TFileStream^ f, vector<short int>& data)
{
   char data_char;
   unsigned long n_data_file, data_size_file, data_size = sizeof(short int);
   unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
   if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      n_bytes = sizeof(short int) * n_data_file;
      if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
   if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(TFileStream^ f, vector<double>& data)
{
   char data_char;
   unsigned long n_data_file, data_size_file, data_size = sizeof(double);
   unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes)
      return ELOG(charECOM_PathFile, ECOM_PathFile);
   if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      n_bytes = data_size * n_data_file;
      if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
   if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, unsigned char *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, unsigned char *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, float *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, double *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, double *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, short int *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(TFileStream^ f, short int* data, unsigned long long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long long n_bytes;

    if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, short int *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, unsigned short *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(TFileStream^ f, unsigned short* data, unsigned long long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long long n_bytes;

    if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, vector<unsigned short> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(unsigned short);
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      n_bytes = sizeof(unsigned short) * n_data_file;
      if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, unsigned short *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, int *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, vector<int> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(int);
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      n_bytes = sizeof(int) * n_data_file;
      if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, int *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;
short int data_short;
int i;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size)
   {
      if (data_size_file == 2)
      {
         n_bytes = sizeof(n_data_file);
         if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
         if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

         if (n_data_file > 0)
         {
            n_bytes = sizeof(data_short) * n_data_file;
            for (i = 0; i < n_data_file; i++)
            {
               if (FS_Read(f, (char*)&data_short, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
               data[i] = data_short;
            }
         }

         n_bytes = sizeof(data_char);
         if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
         if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
         return ECOM_NONE;
      }
      else return ELOG(charECOM_PathFile, ECOM_PathFile);
   }

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, unsigned int *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, bool *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;
int data_int;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size)
   {
      if (data_size_file == 4)
      {
         n_bytes = sizeof(n_data_file);
         if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
         if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

         if (n_data_file > 0)
         {
            n_bytes = data_size_file * n_data_file;
            if (FS_Read(f, (char*)&data_int, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
         }

         n_bytes = sizeof(data_char);
         if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
         if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
         (*data) = data_int == 1 ? true : false;
      }
      else return ELOG(charECOM_PathFile, ECOM_PathFile);
   }
   else
   {
      n_bytes = sizeof(n_data_file);
      if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
      if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

      if (n_data_file > 0)
      {
         n_bytes = sizeof((*data)) * n_data_file;
         if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
      }

      n_bytes = sizeof(data_char);
      if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
      if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
   }
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, unsigned long *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, unsigned long *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, long *data, unsigned long n_data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, long *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, int64 *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, vector<int64> &data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof(int64);
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);

   if (n_data_file > 0)
   {
      data.resize(n_data_file);
      n_bytes = sizeof(int64) * n_data_file;
      if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField (TFileStream ^f, uint64 *data)
{
char data_char;
unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
unsigned long n_data = 1;
unsigned long n_bytes;

   if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
   if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(data_size_file);
   if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (data_size_file != data_size) return ELOG(charECOM_PathFile,ECOM_PathFile);

   n_bytes = sizeof(n_data_file);
   if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

   if (n_data_file > 0)
   {
      n_bytes = sizeof((*data)) * n_data_file;
      if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
   }

   n_bytes = sizeof(data_char);
   if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile,ECOM_PathFile);
	if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile,ECOM_PathFile);
   return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int PositionField(TFileStream^ f, __int64* position, unsigned long data_size, bool error_log)
{
    char data_char;
    unsigned long n_data_file;
    unsigned long n_bytes, data_size_file;
    int result = ECOM_NONE;
    __int64 start_position;

    if (f == nullptr) return ELOG(charECOM_Parameter, ECOM_Parameter);
    start_position = f->Position;
    if (position != NULL) *position = start_position;
    try
    {
        n_bytes = sizeof(data_char);
        if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }
        if (data_char != APPBIN_iCAMPO)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }

        n_bytes = sizeof(data_size_file);
        if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }
        if (data_size_file != data_size)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }

        n_bytes = sizeof(n_data_file);
        if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }

        if (n_data_file == 0 && position != NULL) *position = -1;
        f->Position += (n_data_file * data_size);

        n_bytes = sizeof(data_char);
        if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }
        if (data_char != APPBIN_fCAMPO)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }
    }
    finally
    {
        if (result < 0)
        {
            f->Position = start_position;
            if (position != NULL) *position = -1;
        }
    }
    return result;
}

// _____________________________________________________________________________
// ------ fstream Type Write Access
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, char* data, unsigned long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, AnsiString data)
{
    char data_char;
    unsigned long data_size = 1;
    uint64 n_bytes;
    unsigned long n_data;

    n_data = (unsigned long)data.length() + 1;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = n_data;
        if (FS_Write(f, (char*)data.c_str(), n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, float* data, unsigned long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, vector<float>& data)
{
    char data_char;
    unsigned long data_size = sizeof(float);
    unsigned long n_data = (unsigned long)data.size();
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(float) * n_data;
        if (FS_Write(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, unsigned char* data, unsigned long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, unsigned char data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, float data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, double* data, unsigned long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, double data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, short int* data, unsigned long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, short int* data, unsigned long long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, vector<short int>& data)
{
    char data_char;
    unsigned long data_size = sizeof(short int);
    unsigned long n_data = (unsigned long)data.size();
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(short int) * n_data;
        if (FS_Write(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, vector<double>& data)
{
    char data_char;
    unsigned long data_size = sizeof(double);
    unsigned long n_data = (unsigned long)data.size();
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = data_size * n_data;
        if (FS_Write(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, short int data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, unsigned short* data, unsigned long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, unsigned short* data, unsigned long long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, vector<unsigned short>& data)
{
    char data_char;
    unsigned long data_size = sizeof(unsigned short);
    unsigned long n_data = (unsigned long)data.size();
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = data_size * n_data;
        if (FS_Write(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, unsigned short data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, int* data, unsigned long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, vector<int>& data)
{
    char data_char;
    unsigned long data_size = sizeof(int);
    unsigned long n_data = (unsigned long)data.size();
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = data_size * n_data;
        if (FS_Write(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, int data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, unsigned int data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, bool data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, unsigned long* data, unsigned long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, unsigned long data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, long* data, unsigned long n_data)
{
    char data_char;
    unsigned long data_size = sizeof((*data));
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);
        n_bytes = sizeof((*data)) * n_data;
        if (FS_Write(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, long data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, int64 data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, vector<int64>& data)
{
    char data_char;
    unsigned long data_size = sizeof(int64);
    unsigned long n_data = (unsigned long)data.size();
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(int64) * n_data;
        if (FS_Write(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int WriteField(fstream &f, uint64 data)
{
    char data_char;
    unsigned long data_size = sizeof(data);
    unsigned long n_data = 1;
    uint64 n_bytes;

    data_char = APPBIN_iCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size);
    if (FS_Write(f, (char*)&data_size, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data);
    if (FS_Write(f, (char*)&n_data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data > 0)
    {
        n_bytes = sizeof(data) * n_data;
        if (FS_Write(f, (char*)&data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    data_char = APPBIN_fCAMPO;
    n_bytes = sizeof(data_char);
    if (FS_Write(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}


// _____________________________________________________________________________
// ------ TFileStream Type Read Access
// =============================================================================

// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, char* data, unsigned long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;
    int result = ECOM_NONE;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data)
        return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = result = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return result;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, AnsiString* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = data_size * n_data_file;
        data->resize(n_bytes);
        if (data->length() < n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
        if (FS_Read(f, (char*)data->c_str(), n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, float* data, unsigned long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, vector<float>& data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof(float);
    uint64 n_bytes;

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        data.resize(n_data_file);
        n_bytes = sizeof(float) * n_data_file;
        if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, vector<short int>& data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof(short int);
    uint64 n_bytes;

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        data.resize(n_data_file);
        n_bytes = sizeof(short int) * n_data_file;
        if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, vector<double>& data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof(double);
    uint64 n_bytes;

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes)
        return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        data.resize(n_data_file);
        n_bytes = data_size * n_data_file;
        if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, unsigned char* data, unsigned long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, unsigned char* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, float* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, double* data, unsigned long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, double* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, short int* data, unsigned long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, short int* data, unsigned long long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, short int* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, unsigned short* data, unsigned long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, unsigned short* data, unsigned long long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, vector<unsigned short>& data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof(unsigned short);
    uint64 n_bytes;

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        data.resize(n_data_file);
        n_bytes = sizeof(unsigned short) * n_data_file;
        if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, unsigned short* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, int* data, unsigned long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, vector<int>& data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof(int);
    uint64 n_bytes;

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        data.resize(n_data_file);
        n_bytes = sizeof(int) * n_data_file;
        if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, int* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;
    short int data_short;
    int i;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size)
    {
        if (data_size_file == 2)
        {
            n_bytes = sizeof(n_data_file);
            if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
            if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

            if (n_data_file > 0)
            {
                n_bytes = sizeof(data_short) * n_data_file;
                for (i = 0; i < n_data_file; i++)
                {
                    if (FS_Read(f, (char*)&data_short, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
                    data[i] = data_short;
                }
            }

            n_bytes = sizeof(data_char);
            if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
            if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
            return ECOM_NONE;
        }
        else return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, unsigned int* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, bool* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;
    int data_int;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size)
    {
        if (data_size_file == 4)
        {
            n_bytes = sizeof(n_data_file);
            if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
            if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

            if (n_data_file > 0)
            {
                n_bytes = data_size_file * n_data_file;
                if (FS_Read(f, (char*)&data_int, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
            }

            n_bytes = sizeof(data_char);
            if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
            if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
            (*data) = data_int == 1 ? true : false;
        }
        else return ELOG(charECOM_PathFile, ECOM_PathFile);
    }
    else
    {
        n_bytes = sizeof(n_data_file);
        if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
        if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

        if (n_data_file > 0)
        {
            n_bytes = sizeof((*data)) * n_data_file;
            if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
        }

        n_bytes = sizeof(data_char);
        if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
        if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, unsigned long* data, unsigned long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, unsigned long* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, long* data, unsigned long n_data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, long* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, int64* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, vector<int64>& data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof(int64);
    uint64 n_bytes;

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);

    if (n_data_file > 0)
    {
        data.resize(n_data_file);
        n_bytes = sizeof(int64) * n_data_file;
        if (FS_Read(f, (char*)&data[0], n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int ReadField(fstream &f, uint64* data)
{
    char data_char;
    unsigned long n_data_file, data_size_file, data_size = sizeof((*data));
    unsigned long n_data = 1;
    uint64 n_bytes;

    if (data == NULL) return ELOG(charECOM_Parameter, ECOM_Parameter);

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_iCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(data_size_file);
    if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_size_file != data_size) return ELOG(charECOM_PathFile, ECOM_PathFile);

    n_bytes = sizeof(n_data_file);
    if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (n_data_file > n_data) return ELOG(charECOM_Parameter, ECOM_Parameter);

    if (n_data_file > 0)
    {
        n_bytes = sizeof((*data)) * n_data_file;
        if (FS_Read(f, (char*)data, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    }

    n_bytes = sizeof(data_char);
    if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes) return ELOG(charECOM_PathFile, ECOM_PathFile);
    if (data_char != APPBIN_fCAMPO) return ELOG(charECOM_PathFile, ECOM_PathFile);
    return ECOM_NONE;
}
// -----------------------------------------------------------------------------
/**

*/
// -----------------------------------------------------------------------------
int PositionField(fstream &f, __int64* position, unsigned long data_size, bool error_log)
{
    char data_char;
    unsigned long n_data_file, data_size_file;
    uint64 n_bytes;
    int result = ECOM_NONE;
    __int64 start_position;

    start_position = f.tellg();
    if (position != NULL) *position = start_position;
    try
    {
        n_bytes = sizeof(data_char);
        if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }
        if (data_char != APPBIN_iCAMPO)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }

        n_bytes = sizeof(data_size_file);
        if (FS_Read(f, (char*)&data_size_file, n_bytes) != n_bytes)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }
        if (data_size_file != data_size)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }

        n_bytes = sizeof(n_data_file);
        if (FS_Read(f, (char*)&n_data_file, n_bytes) != n_bytes)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }

        if (n_data_file == 0 && position != NULL) *position = -1;
        f.seekg((uint64)f.tellg() + ((uint64)n_data_file * (uint64)data_size));

        n_bytes = sizeof(data_char);
        if (FS_Read(f, (char*)&data_char, n_bytes) != n_bytes)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }
        if (data_char != APPBIN_fCAMPO)
        {
            if (!error_log) return result = ECOM_PathFile;
            else return result = ELOG(charECOM_PathFile, ECOM_PathFile);
        }
    }
    finally
    {
        if (result < 0)
        {
            //f.seekg(start_position);
            if (position != NULL) *position = -1;
        }
    }
    return result;
}
