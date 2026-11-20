!-------------------------------------------------------------------------------!
!  Copyright 2009-2021 Barcelona Supercomputing Center                          !
!                                                                               !
!  This file is part of the DLB library.                                        !
!                                                                               !
!  DLB is free software: you can redistribute it and/or modify                  !
!  it under the terms of the GNU Lesser General Public License as published by  !
!  the Free Software Foundation, either version 3 of the License, or            !
!  (at your option) any later version.                                          !
!                                                                               !
!  DLB is distributed in the hope that it will be useful,                       !
!  but WITHOUT ANY WARRANTY; without even the implied warranty of               !
!  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the                !
!  GNU Lesser General Public License for more details.                          !
!                                                                               !
!  You should have received a copy of the GNU Lesser General Public License     !
!  along with DLB.  If not, see <https://www.gnu.org/licenses/>.                !
!-------------------------------------------------------------------------------!

program test
    use iso_c_binding
    implicit none
    include 'dlbf.h'
    include 'dlbf_talp.h'
    integer, parameter :: N = 100
    integer :: i, err
    type(dlb_monitor_t), pointer :: dlb_monitor
    type(c_ptr) :: dlb_handle_1, dlb_handle_2, dlb_handle_3
    character(9), pointer :: monitor_name

    err = DLB_Init(0, C_NULL_PTR, "--talp")
    if (err /= DLB_SUCCESS) error stop "dlb_init failed"

    ! initialize global region with 1 measurement
    dlb_handle_1 = DLB_MonitoringRegionGetGlobal()
    err = DLB_MonitoringRegionStart(dlb_handle_1)
    if (err /= DLB_NOUPDT) error stop "dlb_monitoringregionstart failed"
    err = DLB_MonitoringRegionStop(dlb_handle_1)
    if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionstop failed"
    call c_f_pointer(dlb_handle_1, dlb_monitor)
    if (dlb_monitor%num_measurements /= 1) error stop "num_measurements not 1"

    ! check that DLB_GLOBAL_REGION and DLB_GLOBAL_REGION_INT identify the global region
    err = DLB_MonitoringRegionStart(DLB_GLOBAL_REGION)
    err = DLB_MonitoringRegionStop(transfer(DLB_GLOBAL_REGION_INT, c_null_ptr))
    if (dlb_monitor%num_measurements /= 2) error stop "num_measurements not 2"

    ! register custom regions
    dlb_handle_1 = DLB_MonitoringRegionRegister("region 1")
    if (.not. c_associated(dlb_handle_1)) error stop "handle 1 not associated"
    dlb_handle_2 = DLB_MonitoringRegionRegister("region 2")
    if (.not. c_associated(dlb_handle_2)) error stop "handle 2 not associated"
    dlb_handle_3 = DLB_MonitoringRegionRegister("")
    if (.not. c_associated(dlb_handle_3)) error stop "handle 3 not associated"

    do i=1, N
        ! monitorized region
        err = DLB_MonitoringRegionStart(dlb_handle_1)
        if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionstart failed"

        ! nested monitoring region
        err = DLB_MonitoringRegionStart(dlb_handle_2)
        if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionstart (nested) failed"
        err = DLB_MonitoringRegionStop(dlb_handle_2)
        if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionstop (nested) failed"

        ! nested anonymous monitoring region
        err = DLB_MonitoringRegionStart(dlb_handle_3)
        if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionstart (anonymous) failed"
        err = DLB_MonitoringRegionStop(transfer(DLB_LAST_OPEN_REGION_INT, c_null_ptr))
        if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionstop (anonymous) failed"
        err = DLB_MonitoringRegionStop(dlb_handle_3)
        if (err /= DLB_NOUPDT) error stop "dlb_monitoringregionstop (anonymous) should be NOUPDT"

        ! end monitoring region
        err = DLB_MonitoringRegionStop(dlb_handle_1)
        if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionstop failed"
    enddo

    call c_f_pointer(dlb_handle_1, dlb_monitor)
    call c_f_pointer(dlb_monitor%name_, monitor_name)

    print *, monitor_name
    print *, dlb_monitor%num_measurements
    print *, dlb_monitor%num_resets
    print *, dlb_monitor%elapsed_time

    if (dlb_monitor%num_measurements /= N) error stop "num_measurements not N"
    if (dlb_monitor%elapsed_time <= 0) error stop "elapsed_time not > 0"
    if (dlb_monitor%useful_time <= 0) error stop "useful_time not > 0"
    if (dlb_monitor%mpi_time /= 0) error stop "mpi_time not 0"
    if (dlb_monitor%omp_load_imbalance_time /= 0) error stop "omp_load_imbalance_time not 0"
    if (dlb_monitor%omp_scheduling_time /= 0) error stop "omp_scheduling_time not 0"
    if (dlb_monitor%omp_outside_parallel_time /= 0) error stop "omp_outside_parallel_time not 0"

    err = DLB_MonitoringRegionReport(dlb_handle_1)
    if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionreport failed"
    err = DLB_MonitoringRegionReport(dlb_handle_2)
    if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionreport failed"
    err = DLB_MonitoringRegionReport(dlb_handle_3)
    if (err /= DLB_SUCCESS) error stop "dlb_monitoringregionreport failed"

    err = DLB_Finalize()
    if (err /= DLB_SUCCESS) error stop "dlb_finalize failed"
end program test
