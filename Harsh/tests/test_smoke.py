"""Compile and exercise the C++ application with disposable CSV fixtures.

From OOP_CP root: python3 Harsh/tests/test_smoke.py
Never modifies the user's saved demo catalogue, member register or history.
"""
from pathlib import Path
import csv
import hashlib
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
SOURCES = [
    'Shravani/app/main.cpp',
    'Aditi/membership/MembershipVerification.cpp',
    'Shivani/cart/Checkout.cpp',
    'Aditi/management/OwnerMenu.cpp',
    'Shivani/product/Product.cpp', 'Shivani/product/ProductManager.cpp',
    'Shravani/customer/Customer.cpp', 'Shravani/customer/CustomerManager.cpp',
    'Aditi/discounts/DiscountPolicy.cpp', 'Aditi/discounts/PercentageDiscount.cpp',
    'Aditi/discounts/QuantityDiscount.cpp', 'Aditi/discounts/MembershipDiscount.cpp',
    'Shivani/cart/Cart.cpp', 'Shivani/cart/CartItem.cpp',
    'Harsh/pricing/PricingEngine.cpp', 'Harsh/storage/FileManager.cpp',
]
INCLUDES = [
    'Shravani/app', 'Shravani/customer',
    'Aditi/membership', 'Aditi/management', 'Aditi/discounts',
    'Shivani/cart', 'Shivani/product',
    'Harsh/pricing', 'Harsh/storage',
]
PRODUCT_FIXTURE = '''id,name,category,price,stock
101,Gaming Laptop,Electronics,85000.00,8
102,Wireless Mouse,Accessories,800.00,30
103,Mechanical Keyboard,Accessories,2400.00,15
104,USB-C Hub,Accessories,1600.00,20
'''
MEMBER_FIXTURE = '''membership_id,name,email,status
201,Test Premium,premium@example.com,Active
202,Test Inactive,inactive@example.com,Inactive
'''
TRANSACTION_HEADER = ('timestamp,member_id,customer_name,membership,item_count,subtotal,'
                      'discount_breakdown,total_discount,payable,items\n')
PASS_COUNT = 0


def check(condition, message):
    global PASS_COUNT
    if not condition:
        raise AssertionError(message)
    PASS_COUNT += 1
    print(f'PASS {PASS_COUNT}: {message}')


def saved_data_hashes():
    return {p.name: hashlib.sha256(p.read_bytes()).hexdigest()
            for p in (ROOT / 'Shravani' / 'data').glob('*.csv')}


def create_test_project(base, executable, use_real_data=False):
    sandbox = Path(base) / 'OOP_CP'
    (sandbox / 'Shravani' / 'data').mkdir(parents=True)
    (sandbox / 'Aditi' / 'assets').mkdir(parents=True)
    shutil.copy2(ROOT / 'Aditi' / 'assets' / 'discount_policy.txt',
                 sandbox / 'Aditi' / 'assets' / 'discount_policy.txt')
    if use_real_data:
        for p in (ROOT / 'Shravani' / 'data').glob('*.csv'):
            shutil.copy2(p, sandbox / 'Shravani' / 'data' / p.name)
    else:
        data = sandbox / 'Shravani' / 'data'
        (data / 'products.csv').write_text(PRODUCT_FIXTURE)
        (data / 'members.csv').write_text(MEMBER_FIXTURE)
        (data / 'transactions.csv').write_text(TRANSACTION_HEADER)
    shutil.copy2(executable, sandbox / 'test_app')
    return sandbox


def run(sandbox, commands):
    return subprocess.run(['./test_app'], input=commands, text=True,
                          capture_output=True, cwd=sandbox, timeout=12)


def data_rows(sandbox, name):
    with (sandbox / 'Shravani' / 'data' / name).open(newline='') as stream:
        return list(csv.DictReader(stream))


def stock(sandbox, product_id=102):
    return int(next(r['stock'] for r in data_rows(sandbox, 'products.csv')
                    if r['id'] == str(product_id)))


def main():
    before = saved_data_hashes()
    with tempfile.TemporaryDirectory() as build:
        executable = Path(build) / 'engine'
        command = ['g++', '-std=c++17', '-Wall', '-Wextra', '-pedantic']
        command += [str(ROOT / file) for file in SOURCES]
        command += ['-I' + str(ROOT / inc) for inc in INCLUDES]
        subprocess.run(command + ['-o', str(executable)], check=True)
        check(executable.is_file(), 'All redistributed C++ source files compile with C++17')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            outcome = run(x, '1\n2\n102\n1\n0\nn\n\ny\n0\n0\n')
            check(outcome.returncode == 0 and 'AMOUNT PAYABLE: Rs. 760.00' in outcome.stdout,
                  'Regular checkout charges Rs. 760 after 5% general discount')
            check(stock(x) == 29 and len(data_rows(x, 'transactions.csv')) == 1,
                  'Successful regular sale reduces stock and saves a transaction')
            outcome = run(x, '1\n2\n102\n3\n0\ny\n201\ny\n0\n0\n')
            check(outcome.returncode == 0 and
                  'Verified: Test Premium' in outcome.stdout and
                  'AMOUNT PAYABLE: Rs. 1920.00' in outcome.stdout,
                  'Verified active member gets general, bulk and premium discounts')
            check(stock(x) == 26 and len(data_rows(x, 'transactions.csv')) == 2,
                  'Subsequent purchase persists stock and transaction history')

        for number, label in [(999, 'unknown'), (202, 'inactive')]:
            with tempfile.TemporaryDirectory() as temp:
                x = create_test_project(temp, executable)
                outcome = run(x, f'1\n2\n102\n1\n0\ny\n{number}\nn\n\ny\n0\n0\n')
                check(outcome.returncode == 0 and
                      'Membership not found or inactive' in outcome.stdout and
                      'AMOUNT PAYABLE: Rs. 760.00' in outcome.stdout,
                      f'An {label} membership does not receive premium discount')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            outcome = run(x, '1\n2\n102\n1\n0\nn\n\nn\n0\n0\n')
            check('Purchase cancelled' in outcome.stdout and stock(x) == 30 and
                  not data_rows(x, 'transactions.csv'),
                  'Cancelled checkout does not change stock or transaction history')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            outcome = run(x, '1\n2\n102\n20\n102\n11\n0\nn\n\ny\n0\n0\n')
            check('Total cart quantity exceeds available stock' in outcome.stdout and
                  stock(x) == 10,
                  'Repeated cart entries cannot exceed stock')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            outcome = run(x, '2\n0000\n0000\n0000\n0\n')
            check('Access denied' in outcome.stdout and
                  'SHOP OWNER MENU' not in outcome.stdout,
                  'Incorrect owner PIN cannot access management options')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            outcome = run(x, '2\n2468\n6\n250\nAdded Member\ntest@example.com\n7\n250\ny\n0\n0\n')
            members = data_rows(x, 'members.csv')
            check('Premium membership registered' in outcome.stdout and
                  'Membership status updated' in outcome.stdout and
                  any(r['membership_id'] == '250' and r['status'] == 'Inactive' for r in members),
                  'Owner registration and activation status persist to CSV')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            outcome = run(x, '2\n2468\n3\n101\n1\n5\n3\n101\n2\n4\n0\n0\n')
            changed = next(r for r in data_rows(x, 'products.csv') if r['id'] == '101')
            check('Stock updated: 8 -> 13' in outcome.stdout and
                  'Stock updated: 13 -> 4' in outcome.stdout and changed == {
                      'id': '101', 'name': 'Gaming Laptop', 'category': 'Electronics',
                      'price': '85000.00', 'stock': '4'},
                  'Update Stock changes quantity only, preserving ID/name/category/price')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            outcome = run(x, '2\n2468\n2\n999\nTest Product\nTools\n100\n3\n4\n999\ny\n0\n0\n')
            check('Product added' in outcome.stdout and
                  'Product deleted' in outcome.stdout and
                  all(row['id'] != '999' for row in data_rows(x, 'products.csv')),
                  'Owner can add and delete products')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            outcome = run(x, '2\n2468\n9\n0\n0\n')
            check('Enter a whole number from 0 to 8' in outcome.stdout and
                  'View discount policy' not in outcome.stdout,
                  'Removed option 9 is not displayed or accepted')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            member_file = x / 'Shravani' / 'data' / 'members.csv'
            member_file.unlink()
            outcome = run(x, '2\n2468\n5\n0\n0\n')
            check(outcome.returncode == 0 and 'No registered members' in outcome.stdout and
                  member_file.read_text() == 'membership_id,name,email,status\n',
                  'Missing member register is created empty, without hardcoded sample names')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            bad = x / 'Shravani' / 'data' / 'products.csv'
            bad.write_text('garbage,broken\n')
            outcome = run(x, '0\n')
            check(outcome.returncode != 0 and
                  'Invalid catalogue line' in outcome.stderr and
                  bad.read_text() == 'garbage,broken\n',
                  'Corrupted catalogue is rejected without overwriting user data')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            blank = x / 'Shravani' / 'data' / 'products.csv'
            blank.write_text('id,name,category,price,stock\n')
            outcome = run(x, '1\n1\n0\n0\n')
            check(outcome.returncode == 0 and 'No products available' in outcome.stdout and
                  blank.read_text() == 'id,name,category,price,stock\n',
                  'Intentional empty catalogue is preserved')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable)
            invalid = x / 'Aditi' / 'assets' / 'discount_policy.txt'
            invalid.write_text('GENERAL=wrong\nBULK=10\nPREMIUM=5\nBULK_MINIMUM_QUANTITY=3\n')
            outcome = run(x, '0\n')
            check(outcome.returncode != 0 and 'Application error:' in outcome.stderr,
                  'Invalid discount policy is reported clearly')

        with tempfile.TemporaryDirectory() as temp:
            x = create_test_project(temp, executable, use_real_data=True)
            outcome = run(x, '0\n')
            check(outcome.returncode == 0,
                  'All actual uploaded customer/product/transaction records load successfully')

    check(saved_data_hashes() == before, 'Smoke tests leave all actual uploaded CSV data untouched')
    print(f'\nALL {PASS_COUNT} CHECKS PASSED')


if __name__ == '__main__':
    main()
