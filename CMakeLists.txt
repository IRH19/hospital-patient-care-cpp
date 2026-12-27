cmake_minimum_required(VERSION 3.10)
project(HospitalSystem CXX)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(HospitalSystem
  src/main.cpp
  src/PatientAdmissionClerk.cpp
  src/MedicalSupplyManager.cpp
  src/EmergencyDepartmentOfficer.cpp
  src/AmbulanceDispatcher.cpp)
