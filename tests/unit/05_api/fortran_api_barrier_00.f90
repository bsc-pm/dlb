!-------------------------------------------------------------------------------!
!  Copyright 2009-2023 Barcelona Supercomputing Center                          !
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
    include 'dlbf_drom.h'
    integer, parameter :: N = 100
    integer :: num_cpus
    integer :: err
    type(c_ptr) :: dlb_barrier_1, dlb_barrier_2

    ! Skip test on systems with fewer than 3 CPUs (3 max barriers)
    num_cpus = 0
    err = dlb_drom_getnumcpus(num_cpus)
    if (err /= DLB_SUCCESS) error stop "dlb_drom_getnumcpus failed"
    if (num_cpus < 3) stop

    err = DLB_Init(0, C_NULL_PTR, "--barrier")
    if (err /= DLB_SUCCESS) error stop "dlb_init failed"

    dlb_barrier_1 = DLB_BarrierNamedRegister("barrier 1", DLB_BARRIER_LEWI_OFF)
    if (.not. c_associated(dlb_barrier_1)) error stop "dlb_barriernamedregister (1) failed"
    dlb_barrier_2 = DLB_BarrierNamedRegister("barrier 2", DLB_BARRIER_LEWI_ON)
    if (.not. c_associated(dlb_barrier_2)) error stop "dlb_barriernamedregister (2) failed"

    err = DLB_BarrierNamedAttach(dlb_barrier_2)
    if (err /= DLB_ERR_PERM) error stop "dlb_barriernamedattach failed"

    err = DLB_BarrierNamed(dlb_barrier_2)
    if (err /= DLB_SUCCESS) error stop "dlb_barriernamed failed"

    err = DLB_Printshmem(0, DLB_COLOR_AUTO)
    if (err /= DLB_SUCCESS) error stop "dlb_printshmem failed"

    err = DLB_BarrierNamedDetach(dlb_barrier_1)
    if (err /= DLB_SUCCESS) error stop "dlb_barriernameddetach failed"

    err = DLB_BarrierNamed(dlb_barrier_1)
    if (err /= DLB_NOUPDT) error stop "dlb_barriernamed failed"

    err = DLB_Printshmem(0, DLB_COLOR_AUTO)
    if (err /= DLB_SUCCESS) error stop "dlb_printshmem failed"

    err = DLB_Finalize()
    if (err /= DLB_SUCCESS) error stop "dlb_finalize failed"
end program test
