<?php
/*
* @copyright 2010 Dao Hai Nam
* @copyright Portions Copyright 2003-2009 Zen Cart Development Team
* @copyright Portions Copyright 2003 osCommerce
* @license http://www.zen-cart.com/license/2_0.txt GNU Public License V2.0
*/
  require('includes/application_top.php');
  require('includes/easymart.inc.php');

  //require(DIR_WS_MODULES . zen_get_module_directory('checkout_process.php'));
  require(DIR_WS_CLASSES . 'order.php');
  require(DIR_WS_CLASSES . 'shipping.php');
  require(DIR_WS_CLASSES . 'payment.php');
  require(DIR_WS_CLASSES . 'order_total.php');

  function em_header_elements($action) 
  {
	$content = "<header>";
	$content .= "<action>$action</action>";
	$content .= "<version>1</version>";
	$content .= "</header>";	
	
	return $content;
  }
  
  function em_parse_products($p)
  {
	$r = array();
	$pp = explode("|", $p);
	
	if (!count($pp))
		return false;

		foreach ($pp as $i => $value) {
		$index = strpos($value, "$");
		
		if ($index === false)
		{
			return false;
		}

		$product_id = substr($value, 0, $index);
		$count = substr($value, $index + 1);
		
		//var_dump ($product_id);
		
		if (is_numeric($product_id) && is_numeric($count))
		{
			if (isset($r[$product_id]))
				return false;
				
			$r[(int)$product_id] = (int)$count;
		}
	}
	
	return $r;
  }
  
  function em_count_products_in_category($category_id) {
    global $db;
    $products_count = 0;

	$products_query = "select count(*) as total
					 from " . TABLE_PRODUCTS . " p, " . TABLE_PRODUCTS_TO_CATEGORIES . " p2c
					 where p.products_id = p2c.products_id
					 and p.products_status = '1'
					 and p2c.categories_id = '" . (int)$category_id . "'";

    $products = $db->Execute($products_query);
    $products_count += $products->fields['total'];

    return $products_count;
  }
  
  //return id, text, sub_categories
  function em_get_categories($categories_array = '', $parent_id = '0', $indent = '', $status_setting = '') {
    global $db;

    if (!is_array($categories_array)) $categories_array = array();

    // show based on status
    if ($status_setting != '') {
      $zc_status = " c.categories_status='" . (int)$status_setting . "' and ";
    } else {
      $zc_status = '';
    }

    $categories_query = "select c.categories_id, cd.categories_name, c.categories_status
                         from " . TABLE_CATEGORIES . " c, " . TABLE_CATEGORIES_DESCRIPTION . " cd
                         where " . $zc_status . "
                         parent_id = '" . (int)$parent_id . "'
                         and c.categories_id = cd.categories_id
                         and cd.language_id = '" . (int)$_SESSION['languages_id'] . "'
                         order by sort_order, cd.categories_name";

    $categories = $db->Execute($categories_query);

    while (!$categories->EOF) {
      $category = array('id' => $categories->fields['categories_id'],
                                  'text' => $indent . $categories->fields['categories_name']);

      if ($categories->fields['categories_id'] != $parent_id) {
        $category['sub_categories'] = em_get_categories('', $categories->fields['categories_id'], '', '1');
      }
	  
	  $category['product_count'] = em_count_products_in_category($categories->fields['categories_id']);
	  
	  $categories_array[] = $category;
      $categories->MoveNext();
    }

    return $categories_array;
  } 
  
  function em_print_categories($categories_array = '', $allow_comment, $allow_vote) {
	if (!is_array($categories_array)) $categories_array = array();
	
	$content = '<config>';
	$content .= '<allow-comment value="' . $allow_comment . '" />';
	$content .= '<allow-vote value="' . $allow_vote . '" />';
	$content .= '</config>';
	
	$content .= '<categories>';
	for ($i = 0; $i < sizeof($categories_array); $i++) 
	{
		$id = $categories_array[$i]['id'];

		$content .= '<category>';
		$content .= '<id>' . $id . '</id>';
		$content .= '<text>' . $categories_array[$i]['text'] . '</text>';
		$content .= '<product_count>' . $categories_array[$i]['product_count'] . '</product_count>';
		$content .= em_print_categories($categories_array[$i]['sub_categories']);
		$content .= '</category>';
	}
	$content .=  '</categories>';
	
	return $content;
  }
  
  function em_get_products($category_id = '', $start_index = 0, $page_size = 20) 
  {
    global $db;
	
	$display_limit = "";
	if ($page_size > 0)
	{
		if ($start_index > 0)
		{
			$display_limit = " limit " . (int)$start_index . "," . (int)$page_size;
		}
		else
		{
			$display_limit = " limit " . (int)$page_size;
		}
	}

    $sql = "select p.products_id, pd.products_name, pd.products_viewed, p.products_image, p.products_price, pd.products_description
            from " . TABLE_PRODUCTS . " p, " . TABLE_PRODUCTS_TO_CATEGORIES . " p2c, " . TABLE_PRODUCTS_DESCRIPTION . " pd 
            where p.products_id = p2c.products_id and p.products_id = pd.products_id
			and pd.language_id = 1
            and p2c.categories_id = '" . (int)$category_id . "'" . 
			"and p.products_status = 1" . 
            $display_limit;

    $products = $db->Execute($sql);
	
	if (!is_array($categories_array)) $products_array = array();
	$i = 0;
    while (!$products->EOF) {
      $products_array[$i]['id'] = $products->fields['products_id'];
      $products_array[$i]['category_id'] = $category_id;
      $products_array[$i]['name'] = $products->fields['products_name'];
      $products_array[$i]['viewed'] = $products->fields['products_viewed'];
      $products_array[$i]['image'] = $products->fields['products_image'];
      $products_array[$i]['price'] = $products->fields['products_price'];
      $products_array[$i]['description'] = $products->fields['products_description'];

	  $review_count = 0;
	  $review_status = " and status = 1";
	  $reviews_query_raw = "SELECT COUNT(*) as review_count	FROM " . TABLE_REVIEWS . 
							" WHERE products_id = :productsID " . $review_status;

	  $reviews_query_raw = $db->bindVars($reviews_query_raw, ':productsID', $products->fields['products_id'], 'integer');
	  $reviews = $db->Execute($reviews_query_raw);
	  $reviewsArray = array();
	  if (!$reviews->EOF) {
		$review_count = $reviews->fields['review_count'];
	  }
	  
	  $products_array[$i]['review_count'] = $review_count;
	  
	  $i++;
      $products->MoveNext();
    }

    return $products_array;
}
  
function em_print_products($products_array = '', $start_index = 0, $page_size = 20) 
{
	$search = array("<", ">", "&", "'", "\"");
	$replace = array("&lt;", "&gt;", "&amp;", "&apos;", "&quot;");
	if (!is_array($products_array)) $products_array = array();
	
	$content = '<products>';
	for ($i = 0; $i < sizeof($products_array); $i++) 
	{
		$id = $products_array[$i]['id'];

		$content .= '<product>';
		$content .= '<id>' . $id . '</id>';
		$content .= '<category_id>' . $products_array[$i]['category_id'] . '</category_id>';
		$content .= '<name>' . $products_array[$i]['name'] . '</name>';
		$content .= '<viewed>' . $products_array[$i]['viewed'] . '</viewed>';
		$content .= '<thumb_id>' . $products_array[$i]['image'] . '</thumb_id>';
		$content .= '<price>' . $products_array[$i]['price'] . '</price>';
		$content .= '<description><![CDATA[' . $products_array[$i]['description'] . ']]></description>';
		$content .= '<reviews count="' . $products_array[$i]['review_count'] . '"></reviews>';
		$content .= '</product>';
	}
	$content .=  '</products>';
	
	return $content;
  }
  
  function em_get_thumb_image($image_id)
  {	
 	$cache_file = DIR_FS_EASYMART_CACHE . "/" . md5($image_id) . ".emcache";
	if (file_exists($cache_file))
	{
		$file_time = filemtime($cache_file);
		$current_time = time();
		$diff = $current_time - $file_time;
		
		if ($diff > DIR_FS_EASYMART_CACHE_TIMEOUT)
		{
			unlink($cache_file);
		}
		else
		{
			ob_end_clean();
			header('Content-type: image/png');
			header("EM-Action: product-thumb");
			header("image: " . $image_id);
			readfile($cache_file);

			exit;
		}
	}
    
	$path = DIR_WS_IMAGES . $image_id;
	list($width, $height, $type) = getimagesize($path);
	if ($type == IMAGETYPE_GIF)
	{
		$source = imagecreatefromgif($path);
	}
	elseif ($type == IMAGETYPE_JPEG)
	{
		$source = imagecreatefromjpeg($path);
	}
	elseif ($type == IMAGETYPE_PNG)
	{
		$source = imagecreatefrompng($path);
	}
	elseif ($type == IMAGETYPE_BMP)
	{
		$source = imagecreatefrombmp($path);
	}
	else
	{
		$source = null;
	}
	
	if ($source != null)
	{
		$thumb = imagecreatetruecolor(100, 100);
		imagecopyresized($thumb, $source, 0, 0, 0, 0, 100, 100, $width, $height);
		
		ob_end_clean();
		header('Content-type: image/png');
		header("EM-Action: product-thumb");
		header("image: " . $image_id);
		imagepng($thumb, $cache_file);
		imagedestroy($thumb);
		imagedestroy($source);
		
		readfile($cache_file);
	}
	else 
	{
		print "Unknown image format: " . $image_id;
	}
  }
  
function check_customer($email_address, $password)
  {
	global $db;
    $error = false;

    // Check if email exists
    $check_customer_query = "SELECT customers_id, customers_firstname, customers_lastname, customers_password,
                                    customers_email_address, customers_default_address_id,
                                    customers_authorization, customers_referral
                           FROM " . TABLE_CUSTOMERS . "
                           WHERE customers_email_address = :emailAddress";

    $check_customer_query = $db->bindVars($check_customer_query, ':emailAddress', $email_address, 'string');
    $check_customer = $db->Execute($check_customer_query);

    if (!$check_customer->RecordCount()) {
      $error = true;
    } elseif ($check_customer->fields['customers_authorization'] == '4') {
      // this account is banned
      $error = true;
    } else {
      // Check that password is good
      if (!zen_validate_password($password, $check_customer->fields['customers_password'])) {
        $error = true;
      }
	}
	
	if ($error)
		return false;
	else
	{
		$customer = array();
		
		$customer['id'] = $check_customer->fields['customers_id'];
		$customer['firstname'] = $check_customer->fields['customers_firstname'];
		$customer['lastname'] = $check_customer->fields['customers_lastname'];
		$customer['password'] = $check_customer->fields['customers_password'];
		$customer['email_address'] = $check_customer->fields['customers_email_address'];
		$customer['default_address_id'] = $check_customer->fields['customers_default_address_id'];
		$customer['authorization'] = $check_customer->fields['customers_authorization'];
		$customer['referral'] = $check_customer->fields['customers_referral'];
		
		return $customer;
	}
	
}
  //======================================================================================================
  $action = $_GET["action"];
  
  if ($action == "category")
  {
	$categories_array = em_get_categories();
  
	$content = '<message>';
	$content .= em_header_elements('category');
  
	$content .= '<data>';
	$content .= em_print_categories($categories_array, 'false', 'false');
	$content .= '</data>';
	$content .= '</message>';
  
	header('Content-type: text/xml');
	header("EM-Action: $action");
	print $content;
  }
  else if ($action == "product-list")
  {
	$category_id = $_GET["category"];
	$start_index = 0;
	$page_size = 100;
	if (isset($_GET["start-index"]))
	{
		$start_index = $_GET["start-index"];
	}
	if (isset($_GET["page_size"]))
	{
		$page_size = $_GET["page-size"];
	}
	
	$products_array = em_get_products($category_id, $start_index, $page_size);
  
	$content = '<message>';
	$content .= em_header_elements('product-list');
  
	$content .= '<data>';
	$content .= em_print_products($products_array, $start_index, $page_size);
	$content .= '</data>';
	$content .= '</message>';
  
	header('Content-type: text/xml');
	header("EM-Action: $action");
	print $content;
  }
  else if ($action == "product-thumb")
  {
	$image_id = ($_GET["image"]);
	if (strpos($image_url, "..")) 
	{
		print "Not found: " . $image_id;
	}
	else if (file_exists(DIR_WS_IMAGES . $image_id))
	{
		em_get_thumb_image($image_id);
	}
	else
	{
		print "Not found: " . $image_id;
	}
  }
  /*
  else if ($action == "check-data")
  {
	$customer = false;
	
	if (isset($_GET['login']) && isset($_GET['password']))
	{
		$email_address = zen_db_prepare_input($_GET['login']);
		$password = zen_db_prepare_input($_GET['password']);
		
		$customer = check_customer($email_address, $password);
	}
	
	$content = '<message>';
	$content .= em_header_elements('check-data');
	$content .= '<data>';
	
	if ($customer)
	{
		//return list of shipping modules
	    // $shipping_modules = new shipping;
		// print $shipping_modules;
		// if (sizeof($shipping_modules->$modules)>0) 
		// {
			// for ($i = 0, $n = sizeof($shipping_modules->$modules); $i < $n; $i++) {
				// $content .= $shipping_modules->$modules[i];
			// }
		// }

		$content .= '<status>ok</status>';
		$content .= '<firstname>' . $customer['firstname'] . '</firstname>';
		$content .= '<lastname>' . $customer['lastname'] . '</lastname>';
	}
	else
	{
		$content .= '<status>auth_fail</status>';
	}
	
	$content .= '</data>';
	$content .= '</message>';
  
	header('Content-type: text/xml');
	header("EM-Action: $action");
	print $content;
  }
  */
  else if ($action == "create-order" || $action == "check-data")
  {
	$customer = false;
	$products = false;
	
	$shipping_id = false;
	$payment_id = false;

	if (isset($_GET['payment']))
	{
		if (in_array($_GET['payment'], $available_payment_methods))
		{
			$payment_id = $_GET['payment'];
		}
	}
	if (isset($_GET['shipping']))
	{
		if (in_array($_GET['shipping'], $available_shipping_methods))
		{
			$shipping_id = $_GET['shipping'];
		}
	}
	if ($shipping_id && $payment_id && isset($_GET['login']) && isset($_GET['password']) && isset($_GET['p']))
	{
		$email_address = zen_db_prepare_input($_GET['login']);
		$password = zen_db_prepare_input($_GET['password']);
		
		$customer = check_customer($email_address, $password);
	}
	
	$content = '<message>';
	$content .= em_header_elements($action);
	$content .= '<data>';
	
	if ($customer)
	{
		$products = em_parse_products($_GET['p']);
	
		if ($products != false)
		{
			//set login status
			$_SESSION['customer_id'] = $customer['id'];
			$_SESSION['billto'] = $customer['default_address_id'];
			$_SESSION['sendto'] = $customer['default_address_id'];
			if (isset($_GET['comments']))
			{
				$_SESSION['comments'] = $_GET['comments'];
			}
			
			$shoppingCart = new shoppingCart;
			
			foreach ($products as $product_id => $count)
			{
				$shoppingCart->add_cart($product_id, $count);
			}
			
			$_SESSION['cart'] = $shoppingCart;

			//$content .= $shoppingCart->show_total();

			//
			
			$shipping_modules = new shipping($shipping_id);
			$payment_modules = new payment($payment_id);
			$order_total_modules = new order_total;
			
			$order = new order;
			
			if ($action == "create-order")
			{
				$zco_notifier->notify('NOTIFY_CHECKOUT_PROCESS_BEFORE_ORDER_TOTALS_PROCESS');
				$order_totals = $order_total_modules->process();
				$zco_notifier->notify('NOTIFY_CHECKOUT_PROCESS_AFTER_ORDER_TOTALS_PROCESS');

				// load the before_process function from the payment modules
				$payment_modules->before_process();
				$zco_notifier->notify('NOTIFY_CHECKOUT_PROCESS_AFTER_PAYMENT_MODULES_BEFOREPROCESS');
				// create the order record
				$insert_id = $order->create($order_totals, 2);
				$zco_notifier->notify('NOTIFY_CHECKOUT_PROCESS_AFTER_ORDER_CREATE');
				$payment_modules->after_order_create($insert_id);
				$zco_notifier->notify('NOTIFY_CHECKOUT_PROCESS_AFTER_PAYMENT_MODULES_AFTER_ORDER_CREATE');
				// store the product info to the order
				$order->create_add_products($insert_id);
				$zco_notifier->notify('NOTIFY_CHECKOUT_PROCESS_AFTER_ORDER_CREATE_ADD_PRODUCTS');
				//send email notifications
				//$order->send_order_email($insert_id, 2);
				$zco_notifier->notify('NOTIFY_CHECKOUT_PROCESS_AFTER_SEND_ORDER_EMAIL');
			}

			$_SESSION['cart']->reset(true);

			$order_total_modules->clear_posts();//ICW ADDED FOR CREDIT CLASS SYSTEM
		
			$content .= '<status>ok</status>';
			
			if ($action == "check-data")
			{
				$content .= '<customer>' . $customer['lastname'] . ' ' . $customer['firstname'] . '</customer>';
				$content .= '<total>' . $order->info['total'] . '</total>';
				$content .= '<tax>' . $order->info['tax'] . '</tax>';
				$content .= '<delivery_name>' . $order->delivery['name'] . '</delivery_name>';
				$content .= '<delivery_address>' . $order->delivery['street_address'] . '</delivery_address>';
				$content .= '<delivery_city>' . $order->delivery['city'] . '</delivery_city>';
			}
		}
	}
	elseif ($payment_id == false)
	{
		$content .= '<status>invalid_payment</status>';
	}
	elseif ($shipping_id == false)
	{
		$content .= '<status>invalid_shipping</status>';
	}
	else
	{
		$content .= '<status>auth_fail</status>';
	}
	
	$content .= '</data>';
	$content .= '</message>';
  
	header('Content-type: text/xml');
	header("EM-Action: $action");
	print $content;
  }
  
  
