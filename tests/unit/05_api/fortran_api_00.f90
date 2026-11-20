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
    integer :: err
    type(c_ptr) :: process_mask = C_NULL_PTR

    err = dlb_init(4, C_NULL_PTR, "--drom=0 --barrier=no")
    if (err /= DLB_SUCCESS) error stop "dlb_init failed"

    if (dlb_disable() /= DLB_SUCCESS ) error stop "dlb_disable failed"
    if (dlb_lend() /= DLB_ERR_NOLEWI ) error stop "dlb_lend failed"
    if (dlb_enable() /= DLB_SUCCESS ) error stop "dlb_enable failed"
    if (dlb_setmaxparallelism(1) /= DLB_ERR_NOLEWI ) error stop "dlb_setmaxparallelism failed"
    if (dlb_unsetmaxparallelism() /= DLB_ERR_NOLEWI ) error stop "dlb_unsetmaxparallelism failed"
    if (dlb_setobserverrole(logical(.false.,c_bool)) /= DLB_SUCCESS ) error stop "dlb_setobserverrole failed"

    ! Lend
    if (dlb_lend() /= DLB_ERR_NOLEWI ) error stop "dlb_lend failed"
    if (dlb_lendcpu(0) /= DLB_ERR_NOLEWI ) error stop "dlb_lendcpu failed"
    if (dlb_lendcpus(1) /= DLB_ERR_NOLEWI ) error stop "dlb_lendcpus failed"
    if (dlb_lendcpumask(process_mask) /= DLB_ERR_NOLEWI ) error stop "dlb_lendcpumask failed"

    ! Reclaim
    if (dlb_reclaim() /= DLB_ERR_NOLEWI ) error stop "dlb_reclaim failed"
    if (dlb_reclaimcpu(0) /= DLB_ERR_NOLEWI ) error stop "dlb_reclaimcpu failed"
    if (dlb_reclaimcpus(1) /= DLB_ERR_NOLEWI ) error stop "dlb_reclaimcpus failed"
    if (dlb_reclaimcpumask(process_mask) /= DLB_ERR_NOLEWI ) error stop "dlb_reclaimcpumask failed"

    ! Acquire
    if (dlb_acquirecpu(0) /= DLB_ERR_NOLEWI ) error stop "dlb_acquirecpu failed"
    if (dlb_acquirecpus(1) /= DLB_ERR_NOLEWI ) error stop "dlb_acquirecpus failed"
    if (dlb_acquirecpumask(process_mask) /= DLB_ERR_NOLEWI ) error stop "dlb_acquirecpumask failed"
    if (dlb_acquirecpusinmask(1, process_mask) /= DLB_ERR_NOLEWI ) error stop "dlb_acquirecpusinmask failed"

    ! Borrow
    if (dlb_borrow() /= DLB_ERR_NOLEWI ) error stop "dlb_borrow failed"
    if (dlb_borrowcpu(1) /= DLB_ERR_NOLEWI ) error stop "dlb_borrowcpu failed"
    if (dlb_borrowcpus(1) /= DLB_ERR_NOLEWI ) error stop "dlb_borrowcpus failed"
    if (dlb_borrowcpumask(process_mask) /= DLB_ERR_NOLEWI ) error stop "dlb_borrowcpumask failed"
    if (dlb_borrowcpusinmask(1, process_mask) /= DLB_ERR_NOLEWI ) error stop "dlb_borrowcpusinmask failed"

    ! Return
    if (dlb_return() /= DLB_ERR_NOLEWI ) error stop "dlb_return failed"
    if (dlb_returncpu(0) /= DLB_ERR_NOLEWI ) error stop "dlb_returncpu failed"
    if (dlb_returncpumask(process_mask) /= DLB_ERR_NOLEWI ) error stop "dlb_returncpumask failed"

    ! Barrier
    if (dlb_barrier() /= DLB_ERR_NOCOMP ) error stop "dlb_barrier failed"
    if (dlb_barrierattach() /= DLB_ERR_NOCOMP ) error stop "dlb_barrierattach failed"
    if (dlb_barrierdetach() /= DLB_ERR_NOCOMP ) error stop "dlb_barrierdetach failed"

    err = dlb_finalize()
    if (err /= DLB_SUCCESS) error stop "dlb_finalize failed"
end program test
